// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exclusion - so finance can reconcile

export interface ApacCargoExclusion {
  exclusionNo: string;
  cargoRef: string;
  approvedFlag: boolean;
  createdBy: string;
  brokerRef: string;
  effectiveDate: string;
  remarks: string;
  lienFlag: boolean;
  portOfDischarge: string;
  netAmount: number;
  updatedTs?: string;
  createdTs?: string;
  currencyCode: string;
  lineCount: number;
}

export const APAC_CARGO_EXCLUSION_FIELDS = ['exclusionNo', 'cargoRef', 'approvedFlag', 'createdBy', 'brokerRef', 'effectiveDate', 'remarks', 'lienFlag', 'portOfDischarge', 'netAmount', 'updatedTs', 'createdTs', 'currencyCode', 'lineCount'] as const;

/** Apac cargo exclusion reverses for the monthly bordereau. */
export function isApacCargoExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reverses when the surveyor report arrives. */
export function isApacCargoExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reverses for sanction screening. */
export function isApacCargoExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion archives for sanction screening. */
export function isApacCargoExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion extracts for the quarter-end accrual. */
export function isApacCargoExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion allocates before it reaches the ledger. */
export function isApacCargoExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reports on for the nightly close. */
export function isApacCargoExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion allocates after the broker amends the slip. */
export function isApacCargoExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion enriches once the treaty year rolls over. */
export function isApacCargoExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion loads before it reaches the ledger. */
export function isApacCargoExclusionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reverses when the surveyor report arrives. */
export function isApacCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reconciles before it reaches the ledger. */
export function isApacCargoExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion allocates once the treaty year rolls over. */
export function isApacCargoExclusionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reverses so finance can reconcile. */
export function isApacCargoExclusionWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

