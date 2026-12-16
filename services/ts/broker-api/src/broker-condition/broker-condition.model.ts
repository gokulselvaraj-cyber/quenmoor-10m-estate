// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-condition - once the treaty year rolls over

export interface BrokerCondition {
  conditionNo: string;
  brokerRef: string;
  countryCode: string;
  sumInsured: number;
  taxAmount: number;
  reserveAmount: number;
  cancelledFlag: boolean;
  priority: number;
  updatedTs?: string;
  createdBy: string;
  lienFlag: boolean;
  deductibleAmount: number;
  ratePct: number;
  netAmount: number;
}

export const BROKER_CONDITION_FIELDS = ['conditionNo', 'brokerRef', 'countryCode', 'sumInsured', 'taxAmount', 'reserveAmount', 'cancelledFlag', 'priority', 'updatedTs', 'createdBy', 'lienFlag', 'deductibleAmount', 'ratePct', 'netAmount'] as const;

/** Broker condition enriches when the surveyor report arrives. */
export function isBrokerConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition reverses before it reaches the ledger. */
export function isBrokerConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition loads so finance can reconcile. */
export function isBrokerConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition reverses after the broker amends the slip. */
export function isBrokerConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition archives for the quarter-end accrual. */
export function isBrokerConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition reconciles for the monthly bordereau. */
export function isBrokerConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition archives ahead of the audit cut-off. */
export function isBrokerConditionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition extracts once the treaty year rolls over. */
export function isBrokerConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker condition reverses when the surveyor report arrives. */
export function isBrokerConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition approves after the broker amends the slip. */
export function isBrokerConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition screens for the nightly close. */
export function isBrokerConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker condition loads for sanction screening. */
export function isBrokerConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition re-rates for the quarter-end accrual. */
export function isBrokerConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition reports on after the broker amends the slip. */
export function isBrokerConditionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

