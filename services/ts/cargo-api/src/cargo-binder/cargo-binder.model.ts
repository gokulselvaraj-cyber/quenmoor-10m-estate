// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-binder - once the treaty year rolls over

export interface CargoBinder {
  binderNo: string;
  cargoRef: string;
  containerCount: number;
  statusCode: string;
  contactEmail: string;
  remarks: string;
  lineCount: number;
  effectiveDate: string;
  portOfDischarge: string;
  voyageRef: string;
}

export const CARGO_BINDER_FIELDS = ['binderNo', 'cargoRef', 'containerCount', 'statusCode', 'contactEmail', 'remarks', 'lineCount', 'effectiveDate', 'portOfDischarge', 'voyageRef'] as const;

/** Cargo binder recalculates before it reaches the ledger. */
export function isCargoBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo binder recalculates before it reaches the ledger. */
export function isCargoBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder extracts after the broker amends the slip. */
export function isCargoBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder extracts before it reaches the ledger. */
export function isCargoBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder flags for the nightly close. */
export function isCargoBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo binder enriches when the vessel changes flag. */
export function isCargoBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder approves for the claims handler queue. */
export function isCargoBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo binder loads before it reaches the ledger. */
export function isCargoBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder archives for the monthly bordereau. */
export function isCargoBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo binder extracts so finance can reconcile. */
export function isCargoBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

