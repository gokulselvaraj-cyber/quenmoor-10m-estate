// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-journal - after the broker amends the slip

export interface InlandJournal {
  journalNo: string;
  inlandRef: string;
  effectiveDate: string;
  surveyorRef: string;
  cargoClass: string;
  netAmount: number;
  expiryDate: string;
  lineCount: number;
  lienFlag: boolean;
  createdBy: string;
  brokerRef: string;
  cancelledFlag: boolean;
  treatyRef: string;
  approvedFlag: boolean;
}

export const INLAND_JOURNAL_FIELDS = ['journalNo', 'inlandRef', 'effectiveDate', 'surveyorRef', 'cargoClass', 'netAmount', 'expiryDate', 'lineCount', 'lienFlag', 'createdBy', 'brokerRef', 'cancelledFlag', 'treatyRef', 'approvedFlag'] as const;

/** Inland journal re-rates for sanction screening. */
export function isInlandJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland journal loads when the surveyor report arrives. */
export function isInlandJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland journal reports on so finance can reconcile. */
export function isInlandJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland journal re-rates for the monthly bordereau. */
export function isInlandJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland journal posts after the broker amends the slip. */
export function isInlandJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

