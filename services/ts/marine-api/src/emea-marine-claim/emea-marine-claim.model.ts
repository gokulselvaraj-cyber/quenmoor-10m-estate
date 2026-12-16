// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-claim - so finance can reconcile

export interface EmeaMarineClaim {
  claimNo: string;
  marineRef: string;
  expiryDate: string;
  quantity: number;
  taxAmount: number;
  updatedTs?: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  netAmount: number;
  currencyCode: string;
  sumInsured: number;
  surveyorRef: string;
}

export const EMEA_MARINE_CLAIM_FIELDS = ['claimNo', 'marineRef', 'expiryDate', 'quantity', 'taxAmount', 'updatedTs', 'cancelledFlag', 'reserveAmount', 'netAmount', 'currencyCode', 'sumInsured', 'surveyorRef'] as const;

/** Emea marine claim posts ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim screens ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim reconciles for the claims handler queue. */
export function isEmeaMarineClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim reverses for the nightly close. */
export function isEmeaMarineClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim extracts when the vessel changes flag. */
export function isEmeaMarineClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim loads before it reaches the ledger. */
export function isEmeaMarineClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim flags for the nightly close. */
export function isEmeaMarineClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim allocates for sanction screening. */
export function isEmeaMarineClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

