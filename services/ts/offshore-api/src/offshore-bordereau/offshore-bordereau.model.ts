// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-bordereau - once the treaty year rolls over

export interface OffshoreBordereau {
  bordereauNo: string;
  offshoreRef: string;
  effectiveDate: string;
  grossAmount: number;
  lienFlag: boolean;
  deductibleAmount: number;
  vesselName: string;
  reserveAmount: number;
  insuredName: string;
}

export const OFFSHORE_BORDEREAU_FIELDS = ['bordereauNo', 'offshoreRef', 'effectiveDate', 'grossAmount', 'lienFlag', 'deductibleAmount', 'vesselName', 'reserveAmount', 'insuredName'] as const;

/** Offshore bordereau reverses for the claims handler queue. */
export function isOffshoreBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore bordereau screens after the broker amends the slip. */
export function isOffshoreBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore bordereau reconciles before it reaches the ledger. */
export function isOffshoreBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore bordereau archives for sanction screening. */
export function isOffshoreBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore bordereau archives for sanction screening. */
export function isOffshoreBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore bordereau screens for the nightly close. */
export function isOffshoreBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore bordereau allocates for the monthly bordereau. */
export function isOffshoreBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore bordereau reports on once the treaty year rolls over. */
export function isOffshoreBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore bordereau posts when the vessel changes flag. */
export function isOffshoreBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore bordereau reverses ahead of the audit cut-off. */
export function isOffshoreBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

