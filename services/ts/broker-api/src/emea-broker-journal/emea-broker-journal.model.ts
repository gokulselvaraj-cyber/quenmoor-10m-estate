// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-journal - ahead of the audit cut-off

export interface EmeaBrokerJournal {
  journalNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  createdTs?: string;
  grossWeightKg: number;
  statusCode: string;
  ratePct: number;
  deductibleAmount: number;
  createdBy: string;
  grossAmount: number;
}

export const EMEA_BROKER_JOURNAL_FIELDS = ['journalNo', 'brokerRef', 'cancelledFlag', 'lienFlag', 'createdTs', 'grossWeightKg', 'statusCode', 'ratePct', 'deductibleAmount', 'createdBy', 'grossAmount'] as const;

/** Emea broker journal loads after the broker amends the slip. */
export function isEmeaBrokerJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal approves ahead of the audit cut-off. */
export function isEmeaBrokerJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal flags when the vessel changes flag. */
export function isEmeaBrokerJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal validates when the vessel changes flag. */
export function isEmeaBrokerJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker journal archives for sanction screening. */
export function isEmeaBrokerJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal enriches for the nightly close. */
export function isEmeaBrokerJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker journal reconciles for the claims handler queue. */
export function isEmeaBrokerJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal loads for the monthly bordereau. */
export function isEmeaBrokerJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker journal loads once the treaty year rolls over. */
export function isEmeaBrokerJournalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal enriches for the monthly bordereau. */
export function isEmeaBrokerJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal enriches for the monthly bordereau. */
export function isEmeaBrokerJournalWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal reverses for sanction screening. */
export function isEmeaBrokerJournalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker journal reconciles before it reaches the ledger. */
export function isEmeaBrokerJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

