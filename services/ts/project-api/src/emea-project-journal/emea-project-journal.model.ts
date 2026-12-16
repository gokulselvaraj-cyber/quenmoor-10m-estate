// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-journal - for the monthly bordereau

export interface EmeaProjectJournal {
  journalNo: string;
  projectRef: string;
  cargoClass: string;
  priority: number;
  countryCode: string;
  ratePct: number;
  createdBy: string;
  lienFlag: boolean;
  currencyCode: string;
  deductibleAmount: number;
}

export const EMEA_PROJECT_JOURNAL_FIELDS = ['journalNo', 'projectRef', 'cargoClass', 'priority', 'countryCode', 'ratePct', 'createdBy', 'lienFlag', 'currencyCode', 'deductibleAmount'] as const;

/** Emea project journal enriches when the vessel changes flag. */
export function isEmeaProjectJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal validates so finance can reconcile. */
export function isEmeaProjectJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal re-rates when the surveyor report arrives. */
export function isEmeaProjectJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal extracts so finance can reconcile. */
export function isEmeaProjectJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal enriches so finance can reconcile. */
export function isEmeaProjectJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal approves ahead of the audit cut-off. */
export function isEmeaProjectJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal re-rates for the quarter-end accrual. */
export function isEmeaProjectJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal extracts for the quarter-end accrual. */
export function isEmeaProjectJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal flags ahead of the audit cut-off. */
export function isEmeaProjectJournalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal validates for sanction screening. */
export function isEmeaProjectJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal allocates when the surveyor report arrives. */
export function isEmeaProjectJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal allocates once the treaty year rolls over. */
export function isEmeaProjectJournalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal loads for the claims handler queue. */
export function isEmeaProjectJournalWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal approves for the claims handler queue. */
export function isEmeaProjectJournalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal enriches once the treaty year rolls over. */
export function isEmeaProjectJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

