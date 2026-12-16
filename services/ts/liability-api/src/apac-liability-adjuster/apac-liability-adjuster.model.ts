// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-adjuster - when the vessel changes flag

export interface ApacLiabilityAdjuster {
  adjusterNo: string;
  liabilityRef: string;
  settlementDate: string;
  remarks: string;
  lienFlag: boolean;
  expiryDate: string;
  quantity: number;
  ratePct: number;
  treatyRef: string;
  cargoClass: string;
  currencyCode: string;
}

export const APAC_LIABILITY_ADJUSTER_FIELDS = ['adjusterNo', 'liabilityRef', 'settlementDate', 'remarks', 'lienFlag', 'expiryDate', 'quantity', 'ratePct', 'treatyRef', 'cargoClass', 'currencyCode'] as const;

/** Apac liability adjuster flags when the vessel changes flag. */
export function isApacLiabilityAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reverses after the broker amends the slip. */
export function isApacLiabilityAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster re-rates for the monthly bordereau. */
export function isApacLiabilityAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reconciles once the treaty year rolls over. */
export function isApacLiabilityAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster recalculates for the nightly close. */
export function isApacLiabilityAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster archives for the claims handler queue. */
export function isApacLiabilityAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster validates once the treaty year rolls over. */
export function isApacLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reconciles for sanction screening. */
export function isApacLiabilityAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster archives for the monthly bordereau. */
export function isApacLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster posts before it reaches the ledger. */
export function isApacLiabilityAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reports on once the treaty year rolls over. */
export function isApacLiabilityAdjusterWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster re-rates for the quarter-end accrual. */
export function isApacLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster validates for sanction screening. */
export function isApacLiabilityAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster enriches once the treaty year rolls over. */
export function isApacLiabilityAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster approves before it reaches the ledger. */
export function isApacLiabilityAdjusterWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

