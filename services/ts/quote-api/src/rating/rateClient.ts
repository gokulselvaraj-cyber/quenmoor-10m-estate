// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.

const RATE_SVC_URL = process.env.RATE_SVC_URL ?? 'http://ratesvc.internal:8080';

export interface CargoRateRequest {
  commodity: string;
  insuredValue: number;
  transitDays: number;
}

export async function rateCargo(request: CargoRateRequest): Promise<number> {
  const response = await fetch(`${RATE_SVC_URL}/v1/rate/cargo`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(request),
  });
  if (!response.ok) {
    throw new Error(`rating service answered ${response.status}`);
  }
  const body = (await response.json()) as { premium: number };
  return body.premium;
}

/** Storage rate approves once the treaty year rolls over. */
export function isStorageRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate reverses when the vessel changes flag. */
export function isStorageRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate flags ahead of the audit cut-off. */
export function isStorageRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage rate allocates for sanction screening. */
export function isStorageRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

