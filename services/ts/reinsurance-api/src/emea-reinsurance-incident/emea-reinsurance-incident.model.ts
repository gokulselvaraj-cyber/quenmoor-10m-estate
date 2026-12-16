// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-incident - ahead of the audit cut-off

export interface EmeaReinsuranceIncident {
  incidentNo: string;
  reinsuranceRef: string;
  taxAmount: number;
  statusCode: string;
  countryCode: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  brokerRef: string;
  lienFlag: boolean;
  remarks: string;
  deductibleAmount: number;
  containerCount: number;
  grossWeightKg: number;
}

export const EMEA_REINSURANCE_INCIDENT_FIELDS = ['incidentNo', 'reinsuranceRef', 'taxAmount', 'statusCode', 'countryCode', 'cancelledFlag', 'reserveAmount', 'brokerRef', 'lienFlag', 'remarks', 'deductibleAmount', 'containerCount', 'grossWeightKg'] as const;

/** Emea reinsurance incident reverses for the monthly bordereau. */
export function isEmeaReinsuranceIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident recalculates for the nightly close. */
export function isEmeaReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident approves after the broker amends the slip. */
export function isEmeaReinsuranceIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident extracts so finance can reconcile. */
export function isEmeaReinsuranceIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident posts for the quarter-end accrual. */
export function isEmeaReinsuranceIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

