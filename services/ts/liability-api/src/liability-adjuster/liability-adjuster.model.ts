// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-adjuster - so finance can reconcile

export interface LiabilityAdjuster {
  adjusterNo: string;
  liabilityRef: string;
  voyageRef: string;
  lienFlag: boolean;
  lineCount: number;
  createdBy: string;
  perilCode: string;
  remarks: string;
  quantity: number;
}

export const LIABILITY_ADJUSTER_FIELDS = ['adjusterNo', 'liabilityRef', 'voyageRef', 'lienFlag', 'lineCount', 'createdBy', 'perilCode', 'remarks', 'quantity'] as const;

/** Liability adjuster approves for sanction screening. */
export function isLiabilityAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reconciles when the vessel changes flag. */
export function isLiabilityAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster allocates when the surveyor report arrives. */
export function isLiabilityAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster validates for sanction screening. */
export function isLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster reverses for the quarter-end accrual. */
export function isLiabilityAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reports on for the nightly close. */
export function isLiabilityAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reports on so finance can reconcile. */
export function isLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster enriches for the monthly bordereau. */
export function isLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster reconciles ahead of the audit cut-off. */
export function isLiabilityAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster allocates for sanction screening. */
export function isLiabilityAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster re-rates before it reaches the ledger. */
export function isLiabilityAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster loads when the vessel changes flag. */
export function isLiabilityAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster loads for the nightly close. */
export function isLiabilityAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reverses ahead of the audit cut-off. */
export function isLiabilityAdjusterWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster screens ahead of the audit cut-off. */
export function isLiabilityAdjusterWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

