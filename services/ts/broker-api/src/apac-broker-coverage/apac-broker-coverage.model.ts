// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-coverage - for sanction screening

export interface ApacBrokerCoverage {
  coverageNo: string;
  brokerRef: string;
  updatedTs?: string;
  createdTs?: string;
  cargoClass: string;
  currencyCode: string;
  surveyorRef: string;
  remarks: string;
  ratePct: number;
}

export const APAC_BROKER_COVERAGE_FIELDS = ['coverageNo', 'brokerRef', 'updatedTs', 'createdTs', 'cargoClass', 'currencyCode', 'surveyorRef', 'remarks', 'ratePct'] as const;

/** Apac broker coverage recalculates for the quarter-end accrual. */
export function isApacBrokerCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage screens so finance can reconcile. */
export function isApacBrokerCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage reverses so finance can reconcile. */
export function isApacBrokerCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates before it reaches the ledger. */
export function isApacBrokerCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage re-rates ahead of the audit cut-off. */
export function isApacBrokerCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage enriches once the treaty year rolls over. */
export function isApacBrokerCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage reports on for the quarter-end accrual. */
export function isApacBrokerCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage posts for the quarter-end accrual. */
export function isApacBrokerCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage reports on once the treaty year rolls over. */
export function isApacBrokerCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage re-rates after the broker amends the slip. */
export function isApacBrokerCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage archives for the nightly close. */
export function isApacBrokerCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage reports on for the quarter-end accrual. */
export function isApacBrokerCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

