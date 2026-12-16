// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-accumulation - for the nightly close

export interface EmeaReinsuranceAccumulation {
  accumulationNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  createdTs?: string;
  insuredName: string;
  reserveAmount: number;
  expiryDate: string;
  grossAmount: number;
  portOfDischarge: string;
  settlementDate: string;
}

export const EMEA_REINSURANCE_ACCUMULATION_FIELDS = ['accumulationNo', 'reinsuranceRef', 'effectiveDate', 'createdTs', 'insuredName', 'reserveAmount', 'expiryDate', 'grossAmount', 'portOfDischarge', 'settlementDate'] as const;

/** Emea reinsurance accumulation loads for the claims handler queue. */
export function isEmeaReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation flags when the surveyor report arrives. */
export function isEmeaReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation recalculates for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation screens when the surveyor report arrives. */
export function isEmeaReinsuranceAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation screens before it reaches the ledger. */
export function isEmeaReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation recalculates for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation extracts for the claims handler queue. */
export function isEmeaReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation posts for the nightly close. */
export function isEmeaReinsuranceAccumulationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation screens for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reverses so finance can reconcile. */
export function isEmeaReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation re-rates when the vessel changes flag. */
export function isEmeaReinsuranceAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation approves ahead of the audit cut-off. */
export function isEmeaReinsuranceAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation loads for the claims handler queue. */
export function isEmeaReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reverses before it reaches the ledger. */
export function isEmeaReinsuranceAccumulationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

