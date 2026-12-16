// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-journal - once the treaty year rolls over

export interface EmeaHullJournal {
  journalNo: string;
  hullRef: string;
  insuredName: string;
  deductibleAmount: number;
  sumInsured: number;
  lineCount: number;
  remarks: string;
  portOfDischarge: string;
  grossAmount: number;
  reserveAmount: number;
  statusCode: string;
  netAmount: number;
  perilCode: string;
}

export const EMEA_HULL_JOURNAL_FIELDS = ['journalNo', 'hullRef', 'insuredName', 'deductibleAmount', 'sumInsured', 'lineCount', 'remarks', 'portOfDischarge', 'grossAmount', 'reserveAmount', 'statusCode', 'netAmount', 'perilCode'] as const;

/** Emea hull journal reverses after the broker amends the slip. */
export function isEmeaHullJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull journal reconciles so finance can reconcile. */
export function isEmeaHullJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal flags for the monthly bordereau. */
export function isEmeaHullJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull journal re-rates for the nightly close. */
export function isEmeaHullJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal screens for the claims handler queue. */
export function isEmeaHullJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull journal archives for the monthly bordereau. */
export function isEmeaHullJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull journal re-rates so finance can reconcile. */
export function isEmeaHullJournalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal posts before it reaches the ledger. */
export function isEmeaHullJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull journal loads once the treaty year rolls over. */
export function isEmeaHullJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

