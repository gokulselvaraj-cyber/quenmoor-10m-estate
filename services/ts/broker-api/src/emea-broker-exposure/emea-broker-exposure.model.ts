// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exposure - for sanction screening

export interface EmeaBrokerExposure {
  exposureNo: string;
  brokerRef: string;
  insuredName: string;
  containerCount: number;
  createdBy: string;
  approvedFlag: boolean;
  sumInsured: number;
  portOfDischarge: string;
  cancelledFlag: boolean;
  remarks: string;
  reserveAmount: number;
  surveyorRef: string;
  createdTs?: string;
  settlementDate: string;
}

export const EMEA_BROKER_EXPOSURE_FIELDS = ['exposureNo', 'brokerRef', 'insuredName', 'containerCount', 'createdBy', 'approvedFlag', 'sumInsured', 'portOfDischarge', 'cancelledFlag', 'remarks', 'reserveAmount', 'surveyorRef', 'createdTs', 'settlementDate'] as const;

/** Emea broker exposure reports on once the treaty year rolls over. */
export function isEmeaBrokerExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exposure flags after the broker amends the slip. */
export function isEmeaBrokerExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure flags for the nightly close. */
export function isEmeaBrokerExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

