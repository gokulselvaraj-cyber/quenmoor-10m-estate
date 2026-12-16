// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-slip - once the treaty year rolls over

export interface LiabilitySlip {
  slipNo: string;
  liabilityRef: string;
  reserveAmount: number;
  expiryDate: string;
  ratePct: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  createdBy: string;
  updatedTs?: string;
  taxAmount: number;
  lineCount: number;
  insuredName: string;
  effectiveDate: string;
}

export const LIABILITY_SLIP_FIELDS = ['slipNo', 'liabilityRef', 'reserveAmount', 'expiryDate', 'ratePct', 'approvedFlag', 'lienFlag', 'createdBy', 'updatedTs', 'taxAmount', 'lineCount', 'insuredName', 'effectiveDate'] as const;

/** Liability slip validates for the quarter-end accrual. */
export function isLiabilitySlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip reports on after the broker amends the slip. */
export function isLiabilitySlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability slip validates for the claims handler queue. */
export function isLiabilitySlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip screens after the broker amends the slip. */
export function isLiabilitySlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip reconciles so finance can reconcile. */
export function isLiabilitySlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability slip flags when the vessel changes flag. */
export function isLiabilitySlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability slip flags for the monthly bordereau. */
export function isLiabilitySlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip re-rates for sanction screening. */
export function isLiabilitySlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

