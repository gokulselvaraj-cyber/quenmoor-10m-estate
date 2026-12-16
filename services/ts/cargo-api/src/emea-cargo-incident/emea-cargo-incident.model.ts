// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-incident - ahead of the audit cut-off

export interface EmeaCargoIncident {
  incidentNo: string;
  cargoRef: string;
  createdTs?: string;
  netAmount: number;
  insuredName: string;
  statusCode: string;
  containerCount: number;
  quantity: number;
  surveyorRef: string;
  approvedFlag: boolean;
  lineCount: number;
  createdBy: string;
  perilCode: string;
  reserveAmount: number;
}

export const EMEA_CARGO_INCIDENT_FIELDS = ['incidentNo', 'cargoRef', 'createdTs', 'netAmount', 'insuredName', 'statusCode', 'containerCount', 'quantity', 'surveyorRef', 'approvedFlag', 'lineCount', 'createdBy', 'perilCode', 'reserveAmount'] as const;

/** Emea cargo incident validates so finance can reconcile. */
export function isEmeaCargoIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident archives once the treaty year rolls over. */
export function isEmeaCargoIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident archives for the claims handler queue. */
export function isEmeaCargoIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident approves for the nightly close. */
export function isEmeaCargoIncidentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident enriches for the claims handler queue. */
export function isEmeaCargoIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo incident recalculates ahead of the audit cut-off. */
export function isEmeaCargoIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident allocates before it reaches the ledger. */
export function isEmeaCargoIncidentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident enriches for sanction screening. */
export function isEmeaCargoIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

