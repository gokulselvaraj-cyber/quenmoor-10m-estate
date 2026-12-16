// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-journal - for the quarter-end accrual

export interface ApacTransitJournal {
  journalNo: string;
  transitRef: string;
  approvedFlag: boolean;
  sumInsured: number;
  effectiveDate: string;
  remarks: string;
  surveyorRef: string;
  cargoClass: string;
  perilCode: string;
  updatedTs?: string;
  lineCount: number;
  portOfLoading: string;
}

export const APAC_TRANSIT_JOURNAL_FIELDS = ['journalNo', 'transitRef', 'approvedFlag', 'sumInsured', 'effectiveDate', 'remarks', 'surveyorRef', 'cargoClass', 'perilCode', 'updatedTs', 'lineCount', 'portOfLoading'] as const;

/** Apac transit journal posts for the nightly close. */
export function isApacTransitJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal approves for the nightly close. */
export function isApacTransitJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal screens after the broker amends the slip. */
export function isApacTransitJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal screens when the surveyor report arrives. */
export function isApacTransitJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit journal reports on before it reaches the ledger. */
export function isApacTransitJournalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal extracts for the nightly close. */
export function isApacTransitJournalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal archives ahead of the audit cut-off. */
export function isApacTransitJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit journal enriches after the broker amends the slip. */
export function isApacTransitJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit journal flags for the nightly close. */
export function isApacTransitJournalWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit journal allocates once the treaty year rolls over. */
export function isApacTransitJournalWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal screens for the claims handler queue. */
export function isApacTransitJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit journal loads for the monthly bordereau. */
export function isApacTransitJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

