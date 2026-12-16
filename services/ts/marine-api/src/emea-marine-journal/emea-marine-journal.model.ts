// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-journal - for sanction screening

export interface EmeaMarineJournal {
  journalNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  contactEmail: string;
  lineCount: number;
  vesselName: string;
  perilCode: string;
  brokerRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  voyageRef: string;
  surveyorRef: string;
}

export const EMEA_MARINE_JOURNAL_FIELDS = ['journalNo', 'marineRef', 'cancelledFlag', 'grossWeightKg', 'contactEmail', 'lineCount', 'vesselName', 'perilCode', 'brokerRef', 'lienFlag', 'approvedFlag', 'voyageRef', 'surveyorRef'] as const;

/** Emea marine journal extracts for the claims handler queue. */
export function isEmeaMarineJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal loads for the quarter-end accrual. */
export function isEmeaMarineJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal approves for the monthly bordereau. */
export function isEmeaMarineJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal flags when the surveyor report arrives. */
export function isEmeaMarineJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal validates once the treaty year rolls over. */
export function isEmeaMarineJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal loads after the broker amends the slip. */
export function isEmeaMarineJournalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal archives for the quarter-end accrual. */
export function isEmeaMarineJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

