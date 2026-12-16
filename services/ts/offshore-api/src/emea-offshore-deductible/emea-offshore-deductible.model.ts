// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-deductible - so finance can reconcile

export interface EmeaOffshoreDeductible {
  deductibleNo: string;
  offshoreRef: string;
  quantity: number;
  perilCode: string;
  settlementDate: string;
  grossWeightKg: number;
  createdBy: string;
  expiryDate: string;
  sumInsured: number;
  taxAmount: number;
}

export const EMEA_OFFSHORE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'offshoreRef', 'quantity', 'perilCode', 'settlementDate', 'grossWeightKg', 'createdBy', 'expiryDate', 'sumInsured', 'taxAmount'] as const;

/** Emea offshore deductible extracts for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible flags after the broker amends the slip. */
export function isEmeaOffshoreDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reverses for the claims handler queue. */
export function isEmeaOffshoreDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reconciles before it reaches the ledger. */
export function isEmeaOffshoreDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible loads after the broker amends the slip. */
export function isEmeaOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reports on before it reaches the ledger. */
export function isEmeaOffshoreDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

