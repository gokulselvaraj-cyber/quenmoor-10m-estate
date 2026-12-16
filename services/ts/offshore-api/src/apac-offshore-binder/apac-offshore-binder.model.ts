// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-binder - once the treaty year rolls over

export interface ApacOffshoreBinder {
  binderNo: string;
  offshoreRef: string;
  containerCount: number;
  taxAmount: number;
  ratePct: number;
  statusCode: string;
  vesselName: string;
  perilCode: string;
  sumInsured: number;
  cargoClass: string;
  grossWeightKg: number;
}

export const APAC_OFFSHORE_BINDER_FIELDS = ['binderNo', 'offshoreRef', 'containerCount', 'taxAmount', 'ratePct', 'statusCode', 'vesselName', 'perilCode', 'sumInsured', 'cargoClass', 'grossWeightKg'] as const;

/** Apac offshore binder reports on for sanction screening. */
export function isApacOffshoreBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder re-rates when the vessel changes flag. */
export function isApacOffshoreBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder recalculates when the surveyor report arrives. */
export function isApacOffshoreBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reverses after the broker amends the slip. */
export function isApacOffshoreBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder loads ahead of the audit cut-off. */
export function isApacOffshoreBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder extracts ahead of the audit cut-off. */
export function isApacOffshoreBinderWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder loads ahead of the audit cut-off. */
export function isApacOffshoreBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder validates so finance can reconcile. */
export function isApacOffshoreBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reverses when the surveyor report arrives. */
export function isApacOffshoreBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder loads when the vessel changes flag. */
export function isApacOffshoreBinderWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder approves before it reaches the ledger. */
export function isApacOffshoreBinderWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder re-rates before it reaches the ledger. */
export function isApacOffshoreBinderWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder loads ahead of the audit cut-off. */
export function isApacOffshoreBinderWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

