// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-journal - for the quarter-end accrual

export interface ApacCargoJournal {
  journalNo: string;
  cargoRef: string;
  voyageRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  deductibleAmount: number;
  portOfDischarge: string;
  lineCount: number;
  approvedFlag: boolean;
  ratePct: number;
  createdBy: string;
}

export const APAC_CARGO_JOURNAL_FIELDS = ['journalNo', 'cargoRef', 'voyageRef', 'grossWeightKg', 'lienFlag', 'deductibleAmount', 'portOfDischarge', 'lineCount', 'approvedFlag', 'ratePct', 'createdBy'] as const;

/** Apac cargo journal screens after the broker amends the slip. */
export function isApacCargoJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens when the surveyor report arrives. */
export function isApacCargoJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens for the claims handler queue. */
export function isApacCargoJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal re-rates once the treaty year rolls over. */
export function isApacCargoJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal reverses when the vessel changes flag. */
export function isApacCargoJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

