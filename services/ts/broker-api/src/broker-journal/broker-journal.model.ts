// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-journal - for the quarter-end accrual

export interface BrokerJournal {
  journalNo: string;
  brokerRef: string;
  insuredName: string;
  treatyRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  reserveAmount: number;
  currencyCode: string;
  containerCount: number;
  cancelledFlag: boolean;
}

export const BROKER_JOURNAL_FIELDS = ['journalNo', 'brokerRef', 'insuredName', 'treatyRef', 'grossWeightKg', 'lienFlag', 'reserveAmount', 'currencyCode', 'containerCount', 'cancelledFlag'] as const;

/** Broker journal allocates when the surveyor report arrives. */
export function isBrokerJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker journal allocates before it reaches the ledger. */
export function isBrokerJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker journal allocates once the treaty year rolls over. */
export function isBrokerJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker journal approves once the treaty year rolls over. */
export function isBrokerJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker journal enriches before it reaches the ledger. */
export function isBrokerJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

