// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-incident - for the quarter-end accrual

export interface ApacLiabilityIncident {
  incidentNo: string;
  liabilityRef: string;
  vesselName: string;
  taxAmount: number;
  voyageRef: string;
  cargoClass: string;
  perilCode: string;
  netAmount: number;
  statusCode: string;
  treatyRef: string;
  portOfLoading: string;
  lineCount: number;
  effectiveDate: string;
}

export const APAC_LIABILITY_INCIDENT_FIELDS = ['incidentNo', 'liabilityRef', 'vesselName', 'taxAmount', 'voyageRef', 'cargoClass', 'perilCode', 'netAmount', 'statusCode', 'treatyRef', 'portOfLoading', 'lineCount', 'effectiveDate'] as const;

/** Apac liability incident reconciles so finance can reconcile. */
export function isApacLiabilityIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident posts for the quarter-end accrual. */
export function isApacLiabilityIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident recalculates ahead of the audit cut-off. */
export function isApacLiabilityIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident allocates for the quarter-end accrual. */
export function isApacLiabilityIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident reconciles so finance can reconcile. */
export function isApacLiabilityIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

