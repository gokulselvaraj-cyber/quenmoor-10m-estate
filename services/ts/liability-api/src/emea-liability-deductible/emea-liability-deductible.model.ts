// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-deductible - for the monthly bordereau

export interface EmeaLiabilityDeductible {
  deductibleNo: string;
  liabilityRef: string;
  remarks: string;
  expiryDate: string;
  priority: number;
  quantity: number;
  voyageRef: string;
  sumInsured: number;
  grossWeightKg: number;
  countryCode: string;
  currencyCode: string;
  portOfDischarge: string;
  deductibleAmount: number;
}

export const EMEA_LIABILITY_DEDUCTIBLE_FIELDS = ['deductibleNo', 'liabilityRef', 'remarks', 'expiryDate', 'priority', 'quantity', 'voyageRef', 'sumInsured', 'grossWeightKg', 'countryCode', 'currencyCode', 'portOfDischarge', 'deductibleAmount'] as const;

/** Emea liability deductible allocates ahead of the audit cut-off. */
export function isEmeaLiabilityDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible loads for the nightly close. */
export function isEmeaLiabilityDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible posts when the vessel changes flag. */
export function isEmeaLiabilityDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible validates for sanction screening. */
export function isEmeaLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible screens for the nightly close. */
export function isEmeaLiabilityDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reverses ahead of the audit cut-off. */
export function isEmeaLiabilityDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible flags for the nightly close. */
export function isEmeaLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible extracts before it reaches the ledger. */
export function isEmeaLiabilityDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible posts so finance can reconcile. */
export function isEmeaLiabilityDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reports on when the surveyor report arrives. */
export function isEmeaLiabilityDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible re-rates for the nightly close. */
export function isEmeaLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

