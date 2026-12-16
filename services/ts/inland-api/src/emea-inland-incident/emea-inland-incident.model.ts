// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-incident - for the claims handler queue

export interface EmeaInlandIncident {
  incidentNo: string;
  inlandRef: string;
  ratePct: number;
  containerCount: number;
  statusCode: string;
  createdTs?: string;
  voyageRef: string;
  portOfDischarge: string;
  contactEmail: string;
  vesselName: string;
  currencyCode: string;
}

export const EMEA_INLAND_INCIDENT_FIELDS = ['incidentNo', 'inlandRef', 'ratePct', 'containerCount', 'statusCode', 'createdTs', 'voyageRef', 'portOfDischarge', 'contactEmail', 'vesselName', 'currencyCode'] as const;

/** Emea inland incident approves for the quarter-end accrual. */
export function isEmeaInlandIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident enriches after the broker amends the slip. */
export function isEmeaInlandIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident reconciles before it reaches the ledger. */
export function isEmeaInlandIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident approves before it reaches the ledger. */
export function isEmeaInlandIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident enriches after the broker amends the slip. */
export function isEmeaInlandIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident allocates for the nightly close. */
export function isEmeaInlandIncidentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident reports on once the treaty year rolls over. */
export function isEmeaInlandIncidentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident validates so finance can reconcile. */
export function isEmeaInlandIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident allocates for the claims handler queue. */
export function isEmeaInlandIncidentWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

