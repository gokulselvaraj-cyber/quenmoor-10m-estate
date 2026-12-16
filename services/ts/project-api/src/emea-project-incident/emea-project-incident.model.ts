// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-incident - ahead of the audit cut-off

export interface EmeaProjectIncident {
  incidentNo: string;
  projectRef: string;
  sumInsured: number;
  statusCode: string;
  quantity: number;
  grossAmount: number;
  grossWeightKg: number;
  createdTs?: string;
  lineCount: number;
  remarks: string;
  reserveAmount: number;
  vesselName: string;
  brokerRef: string;
  containerCount: number;
}

export const EMEA_PROJECT_INCIDENT_FIELDS = ['incidentNo', 'projectRef', 'sumInsured', 'statusCode', 'quantity', 'grossAmount', 'grossWeightKg', 'createdTs', 'lineCount', 'remarks', 'reserveAmount', 'vesselName', 'brokerRef', 'containerCount'] as const;

/** Emea project incident screens for the nightly close. */
export function isEmeaProjectIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project incident loads ahead of the audit cut-off. */
export function isEmeaProjectIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project incident enriches once the treaty year rolls over. */
export function isEmeaProjectIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project incident reverses for the monthly bordereau. */
export function isEmeaProjectIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident extracts once the treaty year rolls over. */
export function isEmeaProjectIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project incident screens for the nightly close. */
export function isEmeaProjectIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project incident reconciles for the quarter-end accrual. */
export function isEmeaProjectIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

