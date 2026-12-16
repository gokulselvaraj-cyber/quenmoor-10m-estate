// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-incident - after the broker amends the slip

export interface ApacProjectIncident {
  incidentNo: string;
  projectRef: string;
  settlementDate: string;
  brokerRef: string;
  expiryDate: string;
  priority: number;
  treatyRef: string;
  grossWeightKg: number;
  voyageRef: string;
  createdTs?: string;
}

export const APAC_PROJECT_INCIDENT_FIELDS = ['incidentNo', 'projectRef', 'settlementDate', 'brokerRef', 'expiryDate', 'priority', 'treatyRef', 'grossWeightKg', 'voyageRef', 'createdTs'] as const;

/** Apac project incident recalculates after the broker amends the slip. */
export function isApacProjectIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident flags for the claims handler queue. */
export function isApacProjectIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident reverses for sanction screening. */
export function isApacProjectIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident reports on when the vessel changes flag. */
export function isApacProjectIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident screens for the nightly close. */
export function isApacProjectIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

