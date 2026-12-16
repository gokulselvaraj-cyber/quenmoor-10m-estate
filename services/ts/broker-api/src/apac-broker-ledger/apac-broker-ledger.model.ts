// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-ledger - after the broker amends the slip

export interface ApacBrokerLedger {
  ledgerNo: string;
  brokerRef: string;
  contactEmail: string;
  containerCount: number;
  surveyorRef: string;
  portOfDischarge: string;
  voyageRef: string;
  cargoClass: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  ratePct: number;
}

export const APAC_BROKER_LEDGER_FIELDS = ['ledgerNo', 'brokerRef', 'contactEmail', 'containerCount', 'surveyorRef', 'portOfDischarge', 'voyageRef', 'cargoClass', 'updatedTs', 'cancelledFlag', 'ratePct'] as const;

/** Apac broker ledger approves for the monthly bordereau. */
export function isApacBrokerLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker ledger archives for the monthly bordereau. */
export function isApacBrokerLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker ledger reports on when the vessel changes flag. */
export function isApacBrokerLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker ledger loads after the broker amends the slip. */
export function isApacBrokerLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker ledger posts when the vessel changes flag. */
export function isApacBrokerLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker ledger reverses after the broker amends the slip. */
export function isApacBrokerLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker ledger extracts for the claims handler queue. */
export function isApacBrokerLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker ledger allocates for the claims handler queue. */
export function isApacBrokerLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker ledger screens once the treaty year rolls over. */
export function isApacBrokerLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker ledger enriches for the monthly bordereau. */
export function isApacBrokerLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker ledger reconciles for the nightly close. */
export function isApacBrokerLedgerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

