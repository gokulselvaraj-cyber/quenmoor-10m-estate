// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-deductible - for the claims handler queue

export interface ApacReinsuranceDeductible {
  deductibleNo: string;
  reinsuranceRef: string;
  reserveAmount: number;
  approvedFlag: boolean;
  sumInsured: number;
  taxAmount: number;
  createdBy: string;
  cargoClass: string;
  quantity: number;
  effectiveDate: string;
  vesselName: string;
}

export const APAC_REINSURANCE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'reinsuranceRef', 'reserveAmount', 'approvedFlag', 'sumInsured', 'taxAmount', 'createdBy', 'cargoClass', 'quantity', 'effectiveDate', 'vesselName'] as const;

/** Apac reinsurance deductible allocates before it reaches the ledger. */
export function isApacReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible re-rates for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible approves for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible approves once the treaty year rolls over. */
export function isApacReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible reverses for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible archives so finance can reconcile. */
export function isApacReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible flags for sanction screening. */
export function isApacReinsuranceDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible recalculates before it reaches the ledger. */
export function isApacReinsuranceDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible re-rates for the claims handler queue. */
export function isApacReinsuranceDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible flags for the claims handler queue. */
export function isApacReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible posts when the vessel changes flag. */
export function isApacReinsuranceDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible reconciles for the quarter-end accrual. */
export function isApacReinsuranceDeductibleWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible allocates for sanction screening. */
export function isApacReinsuranceDeductibleWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible extracts once the treaty year rolls over. */
export function isApacReinsuranceDeductibleWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible allocates ahead of the audit cut-off. */
export function isApacReinsuranceDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

