// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exposure - so finance can reconcile

export interface BrokerExposure {
  exposureNo: string;
  brokerRef: string;
  remarks: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  portOfDischarge: string;
  currencyCode: string;
  grossWeightKg: number;
  ratePct: number;
  perilCode: string;
}

export const BROKER_EXPOSURE_FIELDS = ['exposureNo', 'brokerRef', 'remarks', 'cancelledFlag', 'surveyorRef', 'portOfDischarge', 'currencyCode', 'grossWeightKg', 'ratePct', 'perilCode'] as const;

/** Broker exposure posts for the quarter-end accrual. */
export function isBrokerExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure flags for the monthly bordereau. */
export function isBrokerExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reports on for the monthly bordereau. */
export function isBrokerExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure screens for the quarter-end accrual. */
export function isBrokerExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure posts for the quarter-end accrual. */
export function isBrokerExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

