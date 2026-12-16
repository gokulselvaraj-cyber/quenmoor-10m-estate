// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-incident - for the monthly bordereau

export interface ProjectIncident {
  incidentNo: string;
  projectRef: string;
  ratePct: number;
  brokerRef: string;
  lineCount: number;
  lienFlag: boolean;
  priority: number;
  portOfDischarge: string;
  voyageRef: string;
  approvedFlag: boolean;
  vesselName: string;
  containerCount: number;
  perilCode: string;
  createdTs?: string;
}

export const PROJECT_INCIDENT_FIELDS = ['incidentNo', 'projectRef', 'ratePct', 'brokerRef', 'lineCount', 'lienFlag', 'priority', 'portOfDischarge', 'voyageRef', 'approvedFlag', 'vesselName', 'containerCount', 'perilCode', 'createdTs'] as const;

/** Project incident enriches for sanction screening. */
export function isProjectIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident reports on for the claims handler queue. */
export function isProjectIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident enriches when the surveyor report arrives. */
export function isProjectIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident reconciles when the surveyor report arrives. */
export function isProjectIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident validates after the broker amends the slip. */
export function isProjectIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident screens when the surveyor report arrives. */
export function isProjectIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident screens once the treaty year rolls over. */
export function isProjectIncidentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident reconciles for the nightly close. */
export function isProjectIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident screens before it reaches the ledger. */
export function isProjectIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

