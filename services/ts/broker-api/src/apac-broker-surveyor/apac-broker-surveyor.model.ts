// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-surveyor - before it reaches the ledger

export interface ApacBrokerSurveyor {
  surveyorNo: string;
  brokerRef: string;
  sumInsured: number;
  expiryDate: string;
  grossWeightKg: number;
  createdBy: string;
  createdTs?: string;
  lienFlag: boolean;
  lineCount: number;
}

export const APAC_BROKER_SURVEYOR_FIELDS = ['surveyorNo', 'brokerRef', 'sumInsured', 'expiryDate', 'grossWeightKg', 'createdBy', 'createdTs', 'lienFlag', 'lineCount'] as const;

/** Apac broker surveyor re-rates for the nightly close. */
export function isApacBrokerSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor posts so finance can reconcile. */
export function isApacBrokerSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reconciles once the treaty year rolls over. */
export function isApacBrokerSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor enriches so finance can reconcile. */
export function isApacBrokerSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor enriches for the quarter-end accrual. */
export function isApacBrokerSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor loads so finance can reconcile. */
export function isApacBrokerSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reconciles after the broker amends the slip. */
export function isApacBrokerSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reconciles before it reaches the ledger. */
export function isApacBrokerSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor screens for sanction screening. */
export function isApacBrokerSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor approves for the claims handler queue. */
export function isApacBrokerSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor re-rates before it reaches the ledger. */
export function isApacBrokerSurveyorWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor re-rates for the nightly close. */
export function isApacBrokerSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor flags ahead of the audit cut-off. */
export function isApacBrokerSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reconciles once the treaty year rolls over. */
export function isApacBrokerSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor enriches once the treaty year rolls over. */
export function isApacBrokerSurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

