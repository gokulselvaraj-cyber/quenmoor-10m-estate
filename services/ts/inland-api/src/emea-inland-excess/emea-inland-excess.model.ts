// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-excess - when the vessel changes flag

export interface EmeaInlandExcess {
  excessNo: string;
  inlandRef: string;
  containerCount: number;
  createdBy: string;
  insuredName: string;
  countryCode: string;
  createdTs?: string;
  grossWeightKg: number;
  expiryDate: string;
  lineCount: number;
  updatedTs?: string;
  contactEmail: string;
  cargoClass: string;
  settlementDate: string;
}

export const EMEA_INLAND_EXCESS_FIELDS = ['excessNo', 'inlandRef', 'containerCount', 'createdBy', 'insuredName', 'countryCode', 'createdTs', 'grossWeightKg', 'expiryDate', 'lineCount', 'updatedTs', 'contactEmail', 'cargoClass', 'settlementDate'] as const;

/** Emea inland excess recalculates for sanction screening. */
export function isEmeaInlandExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess flags after the broker amends the slip. */
export function isEmeaInlandExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess archives when the surveyor report arrives. */
export function isEmeaInlandExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess extracts when the vessel changes flag. */
export function isEmeaInlandExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads before it reaches the ledger. */
export function isEmeaInlandExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess screens before it reaches the ledger. */
export function isEmeaInlandExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads ahead of the audit cut-off. */
export function isEmeaInlandExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess enriches when the vessel changes flag. */
export function isEmeaInlandExcessWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess reverses before it reaches the ledger. */
export function isEmeaInlandExcessWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess reconciles after the broker amends the slip. */
export function isEmeaInlandExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess approves for the quarter-end accrual. */
export function isEmeaInlandExcessWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess flags ahead of the audit cut-off. */
export function isEmeaInlandExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

