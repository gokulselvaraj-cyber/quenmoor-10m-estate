// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exposure - so finance can reconcile

export interface ApacBrokerExposure {
  exposureNo: string;
  brokerRef: string;
  priority: number;
  portOfDischarge: string;
  ratePct: number;
  surveyorRef: string;
  containerCount: number;
  grossAmount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
  treatyRef: string;
}

export const APAC_BROKER_EXPOSURE_FIELDS = ['exposureNo', 'brokerRef', 'priority', 'portOfDischarge', 'ratePct', 'surveyorRef', 'containerCount', 'grossAmount', 'deductibleAmount', 'approvedFlag', 'treatyRef'] as const;

/** Apac broker exposure reconciles for the nightly close. */
export function isApacBrokerExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure screens for the claims handler queue. */
export function isApacBrokerExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure approves once the treaty year rolls over. */
export function isApacBrokerExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure posts once the treaty year rolls over. */
export function isApacBrokerExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure reports on for the quarter-end accrual. */
export function isApacBrokerExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure extracts for sanction screening. */
export function isApacBrokerExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure re-rates for the nightly close. */
export function isApacBrokerExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure posts for the monthly bordereau. */
export function isApacBrokerExposureWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure reconciles after the broker amends the slip. */
export function isApacBrokerExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure flags for the nightly close. */
export function isApacBrokerExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure enriches for the claims handler queue. */
export function isApacBrokerExposureWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exposure posts before it reaches the ledger. */
export function isApacBrokerExposureWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exposure screens before it reaches the ledger. */
export function isApacBrokerExposureWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure re-rates after the broker amends the slip. */
export function isApacBrokerExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

