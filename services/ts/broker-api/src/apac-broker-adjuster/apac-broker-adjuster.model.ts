// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-adjuster - for sanction screening

export interface ApacBrokerAdjuster {
  adjusterNo: string;
  brokerRef: string;
  reserveAmount: number;
  lineCount: number;
  countryCode: string;
  createdBy: string;
  lienFlag: boolean;
  updatedTs?: string;
  statusCode: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  remarks: string;
  expiryDate: string;
  cancelledFlag: boolean;
}

export const APAC_BROKER_ADJUSTER_FIELDS = ['adjusterNo', 'brokerRef', 'reserveAmount', 'lineCount', 'countryCode', 'createdBy', 'lienFlag', 'updatedTs', 'statusCode', 'approvedFlag', 'grossWeightKg', 'remarks', 'expiryDate', 'cancelledFlag'] as const;

/** Apac broker adjuster reconciles when the surveyor report arrives. */
export function isApacBrokerAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster allocates after the broker amends the slip. */
export function isApacBrokerAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster loads for the nightly close. */
export function isApacBrokerAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster loads before it reaches the ledger. */
export function isApacBrokerAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster reconciles before it reaches the ledger. */
export function isApacBrokerAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster loads after the broker amends the slip. */
export function isApacBrokerAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster approves for the quarter-end accrual. */
export function isApacBrokerAdjusterWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster archives for the monthly bordereau. */
export function isApacBrokerAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster validates ahead of the audit cut-off. */
export function isApacBrokerAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster reports on when the surveyor report arrives. */
export function isApacBrokerAdjusterWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster validates so finance can reconcile. */
export function isApacBrokerAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster re-rates once the treaty year rolls over. */
export function isApacBrokerAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster approves for the monthly bordereau. */
export function isApacBrokerAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster allocates ahead of the audit cut-off. */
export function isApacBrokerAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster reverses for sanction screening. */
export function isApacBrokerAdjusterWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

