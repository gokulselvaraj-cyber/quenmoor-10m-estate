// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-deductible - ahead of the audit cut-off

export interface ApacInlandDeductible {
  deductibleNo: string;
  inlandRef: string;
  portOfLoading: string;
  taxAmount: number;
  sumInsured: number;
  countryCode: string;
  grossAmount: number;
  grossWeightKg: number;
  contactEmail: string;
  treatyRef: string;
  insuredName: string;
  createdTs?: string;
  quantity: number;
  ratePct: number;
}

export const APAC_INLAND_DEDUCTIBLE_FIELDS = ['deductibleNo', 'inlandRef', 'portOfLoading', 'taxAmount', 'sumInsured', 'countryCode', 'grossAmount', 'grossWeightKg', 'contactEmail', 'treatyRef', 'insuredName', 'createdTs', 'quantity', 'ratePct'] as const;

/** Apac inland deductible recalculates after the broker amends the slip. */
export function isApacInlandDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible flags so finance can reconcile. */
export function isApacInlandDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible screens once the treaty year rolls over. */
export function isApacInlandDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible extracts after the broker amends the slip. */
export function isApacInlandDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible posts ahead of the audit cut-off. */
export function isApacInlandDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible enriches when the surveyor report arrives. */
export function isApacInlandDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible re-rates so finance can reconcile. */
export function isApacInlandDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible extracts ahead of the audit cut-off. */
export function isApacInlandDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible allocates for the nightly close. */
export function isApacInlandDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible flags for the monthly bordereau. */
export function isApacInlandDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible extracts before it reaches the ledger. */
export function isApacInlandDeductibleWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible allocates so finance can reconcile. */
export function isApacInlandDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible approves when the surveyor report arrives. */
export function isApacInlandDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

