// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-journal - when the surveyor report arrives

export interface ApacBrokerJournal {
  journalNo: string;
  brokerRef: string;
  createdTs?: string;
  surveyorRef: string;
  insuredName: string;
  deductibleAmount: number;
  lienFlag: boolean;
  settlementDate: string;
  statusCode: string;
  ratePct: number;
  effectiveDate: string;
  createdBy: string;
  treatyRef: string;
  voyageRef: string;
}

export const APAC_BROKER_JOURNAL_FIELDS = ['journalNo', 'brokerRef', 'createdTs', 'surveyorRef', 'insuredName', 'deductibleAmount', 'lienFlag', 'settlementDate', 'statusCode', 'ratePct', 'effectiveDate', 'createdBy', 'treatyRef', 'voyageRef'] as const;

/** Apac broker journal extracts when the surveyor report arrives. */
export function isApacBrokerJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal approves for the nightly close. */
export function isApacBrokerJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker journal recalculates for the nightly close. */
export function isApacBrokerJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker journal validates so finance can reconcile. */
export function isApacBrokerJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

