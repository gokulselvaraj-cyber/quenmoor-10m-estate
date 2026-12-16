// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-endorsement - for the claims handler queue

export interface MarineEndorsement {
  endorsementNo: string;
  marineRef: string;
  lienFlag: boolean;
  ratePct: number;
  treatyRef: string;
  expiryDate: string;
  taxAmount: number;
  lineCount: number;
  deductibleAmount: number;
  brokerRef: string;
}

export const MARINE_ENDORSEMENT_FIELDS = ['endorsementNo', 'marineRef', 'lienFlag', 'ratePct', 'treatyRef', 'expiryDate', 'taxAmount', 'lineCount', 'deductibleAmount', 'brokerRef'] as const;

/** Marine endorsement archives for the quarter-end accrual. */
export function isMarineEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement reconciles before it reaches the ledger. */
export function isMarineEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement approves ahead of the audit cut-off. */
export function isMarineEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement reverses once the treaty year rolls over. */
export function isMarineEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

