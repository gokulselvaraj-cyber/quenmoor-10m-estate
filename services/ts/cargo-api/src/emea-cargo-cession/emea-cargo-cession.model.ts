// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cession - once the treaty year rolls over

export interface EmeaCargoCession {
  cessionNo: string;
  cargoRef: string;
  reserveAmount: number;
  createdTs?: string;
  netAmount: number;
  lineCount: number;
  expiryDate: string;
  taxAmount: number;
  vesselName: string;
  cargoClass: string;
  grossWeightKg: number;
  currencyCode: string;
}

export const EMEA_CARGO_CESSION_FIELDS = ['cessionNo', 'cargoRef', 'reserveAmount', 'createdTs', 'netAmount', 'lineCount', 'expiryDate', 'taxAmount', 'vesselName', 'cargoClass', 'grossWeightKg', 'currencyCode'] as const;

/** Emea cargo cession re-rates before it reaches the ledger. */
export function isEmeaCargoCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cession loads for the monthly bordereau. */
export function isEmeaCargoCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reconciles for sanction screening. */
export function isEmeaCargoCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reconciles when the surveyor report arrives. */
export function isEmeaCargoCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cession archives for the quarter-end accrual. */
export function isEmeaCargoCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reverses so finance can reconcile. */
export function isEmeaCargoCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reconciles when the vessel changes flag. */
export function isEmeaCargoCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cession approves so finance can reconcile. */
export function isEmeaCargoCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reconciles once the treaty year rolls over. */
export function isEmeaCargoCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reports on once the treaty year rolls over. */
export function isEmeaCargoCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession validates for the quarter-end accrual. */
export function isEmeaCargoCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cession loads once the treaty year rolls over. */
export function isEmeaCargoCessionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession screens for the claims handler queue. */
export function isEmeaCargoCessionWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cession re-rates for the monthly bordereau. */
export function isEmeaCargoCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

