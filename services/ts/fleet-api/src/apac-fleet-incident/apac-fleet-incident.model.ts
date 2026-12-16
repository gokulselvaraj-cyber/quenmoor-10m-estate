// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - ahead of the audit cut-off

export interface ApacFleetIncident {
  incidentNo: string;
  fleetRef: string;
  insuredName: string;
  sumInsured: number;
  taxAmount: number;
  portOfDischarge: string;
  statusCode: string;
  voyageRef: string;
  cancelledFlag: boolean;
  settlementDate: string;
}

export const APAC_FLEET_INCIDENT_FIELDS = ['incidentNo', 'fleetRef', 'insuredName', 'sumInsured', 'taxAmount', 'portOfDischarge', 'statusCode', 'voyageRef', 'cancelledFlag', 'settlementDate'] as const;

/** Apac fleet incident enriches after the broker amends the slip. */
export function isApacFleetIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates ahead of the audit cut-off. */
export function isApacFleetIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident approves when the surveyor report arrives. */
export function isApacFleetIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident reports on when the surveyor report arrives. */
export function isApacFleetIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates once the treaty year rolls over. */
export function isApacFleetIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident reconciles ahead of the audit cut-off. */
export function isApacFleetIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident posts for sanction screening. */
export function isApacFleetIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident archives for sanction screening. */
export function isApacFleetIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident flags when the surveyor report arrives. */
export function isApacFleetIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

