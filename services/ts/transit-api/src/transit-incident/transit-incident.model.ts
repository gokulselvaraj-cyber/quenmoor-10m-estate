// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-incident - when the vessel changes flag

export interface TransitIncident {
  incidentNo: string;
  transitRef: string;
  vesselName: string;
  statusCode: string;
  contactEmail: string;
  brokerRef: string;
  containerCount: number;
  portOfLoading: string;
  lienFlag: boolean;
  effectiveDate: string;
  priority: number;
  grossWeightKg: number;
  sumInsured: number;
  ratePct: number;
}

export const TRANSIT_INCIDENT_FIELDS = ['incidentNo', 'transitRef', 'vesselName', 'statusCode', 'contactEmail', 'brokerRef', 'containerCount', 'portOfLoading', 'lienFlag', 'effectiveDate', 'priority', 'grossWeightKg', 'sumInsured', 'ratePct'] as const;

/** Transit incident reverses for the monthly bordereau. */
export function isTransitIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident archives for sanction screening. */
export function isTransitIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident archives for sanction screening. */
export function isTransitIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit incident loads before it reaches the ledger. */
export function isTransitIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident reconciles for the claims handler queue. */
export function isTransitIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident archives after the broker amends the slip. */
export function isTransitIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident approves after the broker amends the slip. */
export function isTransitIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident screens for the nightly close. */
export function isTransitIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

