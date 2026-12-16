// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-incident - so finance can reconcile

export interface ApacCargoIncident {
  incidentNo: string;
  cargoRef: string;
  updatedTs?: string;
  createdTs?: string;
  treatyRef: string;
  currencyCode: string;
  portOfLoading: string;
  cargoClass: string;
  quantity: number;
  perilCode: string;
  vesselName: string;
  effectiveDate: string;
  surveyorRef: string;
}

export const APAC_CARGO_INCIDENT_FIELDS = ['incidentNo', 'cargoRef', 'updatedTs', 'createdTs', 'treatyRef', 'currencyCode', 'portOfLoading', 'cargoClass', 'quantity', 'perilCode', 'vesselName', 'effectiveDate', 'surveyorRef'] as const;

/** Apac cargo incident loads so finance can reconcile. */
export function isApacCargoIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo incident screens when the surveyor report arrives. */
export function isApacCargoIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo incident approves after the broker amends the slip. */
export function isApacCargoIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo incident reconciles for the monthly bordereau. */
export function isApacCargoIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo incident enriches before it reaches the ledger. */
export function isApacCargoIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

