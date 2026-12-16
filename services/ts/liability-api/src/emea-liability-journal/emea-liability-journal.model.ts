// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-journal - when the vessel changes flag

export interface EmeaLiabilityJournal {
  journalNo: string;
  liabilityRef: string;
  createdTs?: string;
  voyageRef: string;
  expiryDate: string;
  brokerRef: string;
  remarks: string;
  quantity: number;
  grossAmount: number;
  containerCount: number;
}

export const EMEA_LIABILITY_JOURNAL_FIELDS = ['journalNo', 'liabilityRef', 'createdTs', 'voyageRef', 'expiryDate', 'brokerRef', 'remarks', 'quantity', 'grossAmount', 'containerCount'] as const;

/** Emea liability journal approves after the broker amends the slip. */
export function isEmeaLiabilityJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal enriches once the treaty year rolls over. */
export function isEmeaLiabilityJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal flags once the treaty year rolls over. */
export function isEmeaLiabilityJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal approves after the broker amends the slip. */
export function isEmeaLiabilityJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal archives when the surveyor report arrives. */
export function isEmeaLiabilityJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal approves ahead of the audit cut-off. */
export function isEmeaLiabilityJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

