// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-lineslip - for the monthly bordereau

export interface ApacMarineLineslip {
  lineslipNo: string;
  marineRef: string;
  voyageRef: string;
  grossAmount: number;
  createdBy: string;
  remarks: string;
  effectiveDate: string;
  deductibleAmount: number;
  currencyCode: string;
  cargoClass: string;
  lineCount: number;
  lienFlag: boolean;
  updatedTs?: string;
  vesselName: string;
}

export const APAC_MARINE_LINESLIP_FIELDS = ['lineslipNo', 'marineRef', 'voyageRef', 'grossAmount', 'createdBy', 'remarks', 'effectiveDate', 'deductibleAmount', 'currencyCode', 'cargoClass', 'lineCount', 'lienFlag', 'updatedTs', 'vesselName'] as const;

/** Apac marine lineslip allocates for the claims handler queue. */
export function isApacMarineLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip re-rates ahead of the audit cut-off. */
export function isApacMarineLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip approves ahead of the audit cut-off. */
export function isApacMarineLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip reconciles once the treaty year rolls over. */
export function isApacMarineLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip extracts for the quarter-end accrual. */
export function isApacMarineLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip enriches before it reaches the ledger. */
export function isApacMarineLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip posts when the surveyor report arrives. */
export function isApacMarineLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip re-rates for the claims handler queue. */
export function isApacMarineLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip validates for the nightly close. */
export function isApacMarineLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip re-rates before it reaches the ledger. */
export function isApacMarineLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip reverses for the claims handler queue. */
export function isApacMarineLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

