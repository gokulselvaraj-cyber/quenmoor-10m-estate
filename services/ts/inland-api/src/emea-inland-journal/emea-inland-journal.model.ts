// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-journal - before it reaches the ledger

export interface EmeaInlandJournal {
  journalNo: string;
  inlandRef: string;
  priority: number;
  currencyCode: string;
  containerCount: number;
  brokerRef: string;
  lineCount: number;
  portOfLoading: string;
  countryCode: string;
  remarks: string;
  ratePct: number;
  approvedFlag: boolean;
}

export const EMEA_INLAND_JOURNAL_FIELDS = ['journalNo', 'inlandRef', 'priority', 'currencyCode', 'containerCount', 'brokerRef', 'lineCount', 'portOfLoading', 'countryCode', 'remarks', 'ratePct', 'approvedFlag'] as const;

/** Emea inland journal approves when the surveyor report arrives. */
export function isEmeaInlandJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland journal archives for the nightly close. */
export function isEmeaInlandJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal reports on for sanction screening. */
export function isEmeaInlandJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal reports on for the nightly close. */
export function isEmeaInlandJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

