// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-journal - for the quarter-end accrual

export interface ProjectJournal {
  journalNo: string;
  projectRef: string;
  createdBy: string;
  netAmount: number;
  remarks: string;
  expiryDate: string;
  cargoClass: string;
  portOfLoading: string;
  contactEmail: string;
  ratePct: number;
  countryCode: string;
  sumInsured: number;
  cancelledFlag: boolean;
  brokerRef: string;
}

export const PROJECT_JOURNAL_FIELDS = ['journalNo', 'projectRef', 'createdBy', 'netAmount', 'remarks', 'expiryDate', 'cargoClass', 'portOfLoading', 'contactEmail', 'ratePct', 'countryCode', 'sumInsured', 'cancelledFlag', 'brokerRef'] as const;

/** Project journal reconciles for the nightly close. */
export function isProjectJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal screens for the monthly bordereau. */
export function isProjectJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal allocates after the broker amends the slip. */
export function isProjectJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal re-rates for the nightly close. */
export function isProjectJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal archives for sanction screening. */
export function isProjectJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal loads once the treaty year rolls over. */
export function isProjectJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal loads for the monthly bordereau. */
export function isProjectJournalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal screens when the vessel changes flag. */
export function isProjectJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal enriches so finance can reconcile. */
export function isProjectJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal loads after the broker amends the slip. */
export function isProjectJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

