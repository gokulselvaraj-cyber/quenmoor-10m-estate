// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-incident - after the broker amends the slip

export interface BrokerIncident {
  incidentNo: string;
  brokerRef: string;
  createdTs?: string;
  expiryDate: string;
  effectiveDate: string;
  currencyCode: string;
  statusCode: string;
  settlementDate: string;
  taxAmount: number;
  deductibleAmount: number;
  countryCode: string;
}

export const BROKER_INCIDENT_FIELDS = ['incidentNo', 'brokerRef', 'createdTs', 'expiryDate', 'effectiveDate', 'currencyCode', 'statusCode', 'settlementDate', 'taxAmount', 'deductibleAmount', 'countryCode'] as const;

/** Broker incident reports on for the nightly close. */
export function isBrokerIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident reconciles so finance can reconcile. */
export function isBrokerIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident re-rates ahead of the audit cut-off. */
export function isBrokerIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident archives for sanction screening. */
export function isBrokerIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident archives after the broker amends the slip. */
export function isBrokerIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident allocates for the claims handler queue. */
export function isBrokerIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident extracts for the monthly bordereau. */
export function isBrokerIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident re-rates for the nightly close. */
export function isBrokerIncidentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident allocates ahead of the audit cut-off. */
export function isBrokerIncidentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident reconciles ahead of the audit cut-off. */
export function isBrokerIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident loads for the monthly bordereau. */
export function isBrokerIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

