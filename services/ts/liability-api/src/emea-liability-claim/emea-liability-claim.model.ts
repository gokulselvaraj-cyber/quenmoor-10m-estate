// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-claim - ahead of the audit cut-off

export interface EmeaLiabilityClaim {
  claimNo: string;
  liabilityRef: string;
  reserveAmount: number;
  perilCode: string;
  createdBy: string;
  brokerRef: string;
  currencyCode: string;
  quantity: number;
  portOfDischarge: string;
  approvedFlag: boolean;
}

export const EMEA_LIABILITY_CLAIM_FIELDS = ['claimNo', 'liabilityRef', 'reserveAmount', 'perilCode', 'createdBy', 'brokerRef', 'currencyCode', 'quantity', 'portOfDischarge', 'approvedFlag'] as const;

/** Emea liability claim reverses for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim approves before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim reverses before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim validates when the surveyor report arrives. */
export function isEmeaLiabilityClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim screens for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim archives after the broker amends the slip. */
export function isEmeaLiabilityClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim posts for the nightly close. */
export function isEmeaLiabilityClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim archives for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim re-rates after the broker amends the slip. */
export function isEmeaLiabilityClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim recalculates so finance can reconcile. */
export function isEmeaLiabilityClaimWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim reports on before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim validates when the surveyor report arrives. */
export function isEmeaLiabilityClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim enriches after the broker amends the slip. */
export function isEmeaLiabilityClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

