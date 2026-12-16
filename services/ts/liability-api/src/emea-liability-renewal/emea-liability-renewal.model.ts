// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-renewal - after the broker amends the slip

export interface EmeaLiabilityRenewal {
  renewalNo: string;
  liabilityRef: string;
  voyageRef: string;
  cargoClass: string;
  remarks: string;
  statusCode: string;
  portOfLoading: string;
  grossWeightKg: number;
  portOfDischarge: string;
  settlementDate: string;
  deductibleAmount: number;
}

export const EMEA_LIABILITY_RENEWAL_FIELDS = ['renewalNo', 'liabilityRef', 'voyageRef', 'cargoClass', 'remarks', 'statusCode', 'portOfLoading', 'grossWeightKg', 'portOfDischarge', 'settlementDate', 'deductibleAmount'] as const;

/** Emea liability renewal loads before it reaches the ledger. */
export function isEmeaLiabilityRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal allocates for the claims handler queue. */
export function isEmeaLiabilityRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability renewal approves once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal loads for sanction screening. */
export function isEmeaLiabilityRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal extracts once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal loads for the nightly close. */
export function isEmeaLiabilityRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal screens ahead of the audit cut-off. */
export function isEmeaLiabilityRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal allocates when the vessel changes flag. */
export function isEmeaLiabilityRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

