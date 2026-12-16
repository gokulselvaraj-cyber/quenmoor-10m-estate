// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-journal - when the surveyor report arrives

export interface TransitJournal {
  journalNo: string;
  transitRef: string;
  settlementDate: string;
  insuredName: string;
  remarks: string;
  createdTs?: string;
  netAmount: number;
  surveyorRef: string;
  deductibleAmount: number;
  quantity: number;
  portOfLoading: string;
}

export const TRANSIT_JOURNAL_FIELDS = ['journalNo', 'transitRef', 'settlementDate', 'insuredName', 'remarks', 'createdTs', 'netAmount', 'surveyorRef', 'deductibleAmount', 'quantity', 'portOfLoading'] as const;

/** Transit journal screens for the claims handler queue. */
export function isTransitJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal loads for the nightly close. */
export function isTransitJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit journal reconciles before it reaches the ledger. */
export function isTransitJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal approves once the treaty year rolls over. */
export function isTransitJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

