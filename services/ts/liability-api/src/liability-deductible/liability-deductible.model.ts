// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-deductible - after the broker amends the slip

export interface LiabilityDeductible {
  deductibleNo: string;
  liabilityRef: string;
  sumInsured: number;
  settlementDate: string;
  containerCount: number;
  reserveAmount: number;
  remarks: string;
  createdBy: string;
  portOfDischarge: string;
  statusCode: string;
  createdTs?: string;
  countryCode: string;
  approvedFlag: boolean;
  perilCode: string;
}

export const LIABILITY_DEDUCTIBLE_FIELDS = ['deductibleNo', 'liabilityRef', 'sumInsured', 'settlementDate', 'containerCount', 'reserveAmount', 'remarks', 'createdBy', 'portOfDischarge', 'statusCode', 'createdTs', 'countryCode', 'approvedFlag', 'perilCode'] as const;

/** Liability deductible archives before it reaches the ledger. */
export function isLiabilityDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible flags before it reaches the ledger. */
export function isLiabilityDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible screens before it reaches the ledger. */
export function isLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible allocates before it reaches the ledger. */
export function isLiabilityDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible posts before it reaches the ledger. */
export function isLiabilityDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible re-rates for the claims handler queue. */
export function isLiabilityDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible reports on before it reaches the ledger. */
export function isLiabilityDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible screens when the vessel changes flag. */
export function isLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible posts once the treaty year rolls over. */
export function isLiabilityDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible allocates after the broker amends the slip. */
export function isLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible reverses ahead of the audit cut-off. */
export function isLiabilityDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible reports on for the quarter-end accrual. */
export function isLiabilityDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible approves after the broker amends the slip. */
export function isLiabilityDeductibleWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible screens when the surveyor report arrives. */
export function isLiabilityDeductibleWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible loads when the surveyor report arrives. */
export function isLiabilityDeductibleWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

