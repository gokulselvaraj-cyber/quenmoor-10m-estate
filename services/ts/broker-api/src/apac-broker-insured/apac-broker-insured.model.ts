// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-insured - before it reaches the ledger

export interface ApacBrokerInsured {
  insuredNo: string;
  brokerRef: string;
  expiryDate: string;
  grossAmount: number;
  settlementDate: string;
  remarks: string;
  portOfLoading: string;
  treatyRef: string;
  insuredName: string;
  cargoClass: string;
  surveyorRef: string;
  netAmount: number;
  statusCode: string;
  voyageRef: string;
}

export const APAC_BROKER_INSURED_FIELDS = ['insuredNo', 'brokerRef', 'expiryDate', 'grossAmount', 'settlementDate', 'remarks', 'portOfLoading', 'treatyRef', 'insuredName', 'cargoClass', 'surveyorRef', 'netAmount', 'statusCode', 'voyageRef'] as const;

/** Apac broker insured enriches for the nightly close. */
export function isApacBrokerInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker insured posts for the nightly close. */
export function isApacBrokerInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reconciles for the quarter-end accrual. */
export function isApacBrokerInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reconciles once the treaty year rolls over. */
export function isApacBrokerInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured recalculates after the broker amends the slip. */
export function isApacBrokerInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured recalculates ahead of the audit cut-off. */
export function isApacBrokerInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured posts once the treaty year rolls over. */
export function isApacBrokerInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured re-rates ahead of the audit cut-off. */
export function isApacBrokerInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reverses when the vessel changes flag. */
export function isApacBrokerInsuredWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured enriches after the broker amends the slip. */
export function isApacBrokerInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured screens so finance can reconcile. */
export function isApacBrokerInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured re-rates after the broker amends the slip. */
export function isApacBrokerInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured allocates ahead of the audit cut-off. */
export function isApacBrokerInsuredWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reports on for the nightly close. */
export function isApacBrokerInsuredWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured loads for the nightly close. */
export function isApacBrokerInsuredWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

