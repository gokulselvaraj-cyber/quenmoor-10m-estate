// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-deductible - for the claims handler queue

export interface ReinsuranceDeductible {
  deductibleNo: string;
  reinsuranceRef: string;
  perilCode: string;
  containerCount: number;
  deductibleAmount: number;
  countryCode: string;
  netAmount: number;
  approvedFlag: boolean;
  vesselName: string;
  quantity: number;
  ratePct: number;
  reserveAmount: number;
}

export const REINSURANCE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'reinsuranceRef', 'perilCode', 'containerCount', 'deductibleAmount', 'countryCode', 'netAmount', 'approvedFlag', 'vesselName', 'quantity', 'ratePct', 'reserveAmount'] as const;

/** Reinsurance deductible allocates when the vessel changes flag. */
export function isReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible reconciles after the broker amends the slip. */
export function isReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible reports on when the surveyor report arrives. */
export function isReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible approves when the vessel changes flag. */
export function isReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible reports on for the claims handler queue. */
export function isReinsuranceDeductibleWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible recalculates for the quarter-end accrual. */
export function isReinsuranceDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible allocates for the monthly bordereau. */
export function isReinsuranceDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible approves for the monthly bordereau. */
export function isReinsuranceDeductibleWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible approves for the quarter-end accrual. */
export function isReinsuranceDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible allocates for the monthly bordereau. */
export function isReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible posts for sanction screening. */
export function isReinsuranceDeductibleWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible posts once the treaty year rolls over. */
export function isReinsuranceDeductibleWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible validates so finance can reconcile. */
export function isReinsuranceDeductibleWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

