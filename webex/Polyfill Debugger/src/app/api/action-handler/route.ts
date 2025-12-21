import { NextResponse } from 'next/server';
import { unsafeHydrateAction } from '@/lib/server-action-polyfill';

export async function POST(req: Request) {
    const nextAction = req.headers.get('next-action');
    
    if (!nextAction) {
        return NextResponse.json({ error: "Missing Next-Action header" }, { status: 400 });
    }

    try {
        const formData = await req.formData();
        unsafeHydrateAction(formData);
        return NextResponse.json({ status: "Action processed" });
    } catch (e: any) {
        return new NextResponse(e.message || "Error", { status: 500 });
    }
}