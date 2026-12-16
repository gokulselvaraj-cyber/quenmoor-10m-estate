// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-journal - after the broker amends the slip

export interface EmeaReinsuranceJournal {
  journalNo: string;
  reinsuranceRef: string;
  currencyCode: string;
  quantity: number;
  netAmount: number;
  updatedTs?: string;
  cargoClass: string;
  sumInsured: number;
  voyageRef: string;
  lienFlag: boolean;
  taxAmount: number;
  treatyRef: string;
  createdTs?: string;
}

export const EMEA_REINSURANCE_JOURNAL_FIELDS = ['journalNo', 'reinsuranceRef', 'currencyCode', 'quantity', 'netAmount', 'updatedTs', 'cargoClass', 'sumInsured', 'voyageRef', 'lienFlag', 'taxAmount', 'treatyRef', 'createdTs'] as const;

/** Emea reinsurance journal reverses for the claims handler queue. */
export function isEmeaReinsuranceJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal flags for sanction screening. */
export function isEmeaReinsuranceJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches for the claims handler queue. */
export function isEmeaReinsuranceJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches for the claims handler queue. */
export function isEmeaReinsuranceJournalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal posts when the surveyor report arrives. */
export function isEmeaReinsuranceJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal allocates after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal posts when the vessel changes flag. */
export function isEmeaReinsuranceJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal archives for the claims handler queue. */
export function isEmeaReinsuranceJournalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal archives before it reaches the ledger. */
export function isEmeaReinsuranceJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

