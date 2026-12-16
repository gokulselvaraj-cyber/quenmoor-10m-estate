// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-surveyor - for the quarter-end accrual

export interface BrokerSurveyor {
  surveyorNo: string;
  brokerRef: string;
  grossWeightKg: number;
  ratePct: number;
  countryCode: string;
  cancelledFlag: boolean;
  taxAmount: number;
  sumInsured: number;
  remarks: string;
  surveyorRef: string;
  createdBy: string;
  perilCode: string;
}

export const BROKER_SURVEYOR_FIELDS = ['surveyorNo', 'brokerRef', 'grossWeightKg', 'ratePct', 'countryCode', 'cancelledFlag', 'taxAmount', 'sumInsured', 'remarks', 'surveyorRef', 'createdBy', 'perilCode'] as const;

/** Broker surveyor approves once the treaty year rolls over. */
export function isBrokerSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor posts so finance can reconcile. */
export function isBrokerSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor flags once the treaty year rolls over. */
export function isBrokerSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor flags for sanction screening. */
export function isBrokerSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor approves for sanction screening. */
export function isBrokerSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor loads so finance can reconcile. */
export function isBrokerSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor reconciles for the nightly close. */
export function isBrokerSurveyorWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor approves for the claims handler queue. */
export function isBrokerSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor recalculates for the monthly bordereau. */
export function isBrokerSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor flags for the claims handler queue. */
export function isBrokerSurveyorWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor recalculates for the nightly close. */
export function isBrokerSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor loads for sanction screening. */
export function isBrokerSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor allocates for the claims handler queue. */
export function isBrokerSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor allocates for the claims handler queue. */
export function isBrokerSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor re-rates for sanction screening. */
export function isBrokerSurveyorWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

