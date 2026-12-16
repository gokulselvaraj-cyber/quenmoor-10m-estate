// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-journal - for the quarter-end accrual

export interface EmeaTransitJournal {
  journalNo: string;
  transitRef: string;
  taxAmount: number;
  voyageRef: string;
  portOfDischarge: string;
  createdTs?: string;
  ratePct: number;
  quantity: number;
  insuredName: string;
  priority: number;
}

export const EMEA_TRANSIT_JOURNAL_FIELDS = ['journalNo', 'transitRef', 'taxAmount', 'voyageRef', 'portOfDischarge', 'createdTs', 'ratePct', 'quantity', 'insuredName', 'priority'] as const;

/** Emea transit journal reports on before it reaches the ledger. */
export function isEmeaTransitJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal enriches before it reaches the ledger. */
export function isEmeaTransitJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal posts before it reaches the ledger. */
export function isEmeaTransitJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal loads when the vessel changes flag. */
export function isEmeaTransitJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal approves for sanction screening. */
export function isEmeaTransitJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

