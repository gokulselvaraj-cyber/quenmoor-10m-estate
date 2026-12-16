// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-binder - once the treaty year rolls over

export interface ApacTransitBinder {
  binderNo: string;
  transitRef: string;
  portOfDischarge: string;
  statusCode: string;
  containerCount: number;
  ratePct: number;
  contactEmail: string;
  cancelledFlag: boolean;
  netAmount: number;
}

export const APAC_TRANSIT_BINDER_FIELDS = ['binderNo', 'transitRef', 'portOfDischarge', 'statusCode', 'containerCount', 'ratePct', 'contactEmail', 'cancelledFlag', 'netAmount'] as const;

/** Apac transit binder re-rates when the vessel changes flag. */
export function isApacTransitBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit binder reverses ahead of the audit cut-off. */
export function isApacTransitBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit binder screens so finance can reconcile. */
export function isApacTransitBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit binder approves for sanction screening. */
export function isApacTransitBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit binder re-rates when the surveyor report arrives. */
export function isApacTransitBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit binder enriches for sanction screening. */
export function isApacTransitBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

