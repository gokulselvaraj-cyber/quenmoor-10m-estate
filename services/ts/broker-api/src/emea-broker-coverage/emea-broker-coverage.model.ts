// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-coverage - for sanction screening

export interface EmeaBrokerCoverage {
  coverageNo: string;
  brokerRef: string;
  taxAmount: number;
  createdTs?: string;
  reserveAmount: number;
  netAmount: number;
  ratePct: number;
  sumInsured: number;
  treatyRef: string;
  portOfDischarge: string;
  surveyorRef: string;
  remarks: string;
  statusCode: string;
  currencyCode: string;
}

export const EMEA_BROKER_COVERAGE_FIELDS = ['coverageNo', 'brokerRef', 'taxAmount', 'createdTs', 'reserveAmount', 'netAmount', 'ratePct', 'sumInsured', 'treatyRef', 'portOfDischarge', 'surveyorRef', 'remarks', 'statusCode', 'currencyCode'] as const;

/** Emea broker coverage recalculates when the surveyor report arrives. */
export function isEmeaBrokerCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage extracts for the monthly bordereau. */
export function isEmeaBrokerCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage posts when the vessel changes flag. */
export function isEmeaBrokerCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage re-rates for the nightly close. */
export function isEmeaBrokerCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage allocates so finance can reconcile. */
export function isEmeaBrokerCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage archives so finance can reconcile. */
export function isEmeaBrokerCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

