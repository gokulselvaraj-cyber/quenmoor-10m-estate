// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-incident - for the monthly bordereau

export interface ReinsuranceIncident {
  incidentNo: string;
  reinsuranceRef: string;
  createdTs?: string;
  lienFlag: boolean;
  statusCode: string;
  vesselName: string;
  voyageRef: string;
  brokerRef: string;
  priority: number;
  currencyCode: string;
  portOfDischarge: string;
  sumInsured: number;
}

export const REINSURANCE_INCIDENT_FIELDS = ['incidentNo', 'reinsuranceRef', 'createdTs', 'lienFlag', 'statusCode', 'vesselName', 'voyageRef', 'brokerRef', 'priority', 'currencyCode', 'portOfDischarge', 'sumInsured'] as const;

/** Reinsurance incident reverses so finance can reconcile. */
export function isReinsuranceIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident reconciles for the nightly close. */
export function isReinsuranceIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident flags ahead of the audit cut-off. */
export function isReinsuranceIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident flags when the surveyor report arrives. */
export function isReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident loads after the broker amends the slip. */
export function isReinsuranceIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident archives for the quarter-end accrual. */
export function isReinsuranceIncidentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident recalculates for the quarter-end accrual. */
export function isReinsuranceIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident validates for the claims handler queue. */
export function isReinsuranceIncidentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

