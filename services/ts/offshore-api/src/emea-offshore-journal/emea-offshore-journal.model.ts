// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-journal - for the monthly bordereau

export interface EmeaOffshoreJournal {
  journalNo: string;
  offshoreRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  countryCode: string;
  cancelledFlag: boolean;
  statusCode: string;
  taxAmount: number;
  reserveAmount: number;
  lineCount: number;
  lienFlag: boolean;
  effectiveDate: string;
  quantity: number;
  surveyorRef: string;
}

export const EMEA_OFFSHORE_JOURNAL_FIELDS = ['journalNo', 'offshoreRef', 'approvedFlag', 'contactEmail', 'countryCode', 'cancelledFlag', 'statusCode', 'taxAmount', 'reserveAmount', 'lineCount', 'lienFlag', 'effectiveDate', 'quantity', 'surveyorRef'] as const;

/** Emea offshore journal archives after the broker amends the slip. */
export function isEmeaOffshoreJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal loads after the broker amends the slip. */
export function isEmeaOffshoreJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal re-rates for the monthly bordereau. */
export function isEmeaOffshoreJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates for the quarter-end accrual. */
export function isEmeaOffshoreJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal re-rates for the claims handler queue. */
export function isEmeaOffshoreJournalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal loads before it reaches the ledger. */
export function isEmeaOffshoreJournalWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal reports on when the surveyor report arrives. */
export function isEmeaOffshoreJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal re-rates for the claims handler queue. */
export function isEmeaOffshoreJournalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

