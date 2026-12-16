// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-incident - for the claims handler queue

export interface FleetIncident {
  incidentNo: string;
  fleetRef: string;
  insuredName: string;
  createdBy: string;
  expiryDate: string;
  updatedTs?: string;
  lineCount: number;
  deductibleAmount: number;
  ratePct: number;
  countryCode: string;
  quantity: number;
}

export const FLEET_INCIDENT_FIELDS = ['incidentNo', 'fleetRef', 'insuredName', 'createdBy', 'expiryDate', 'updatedTs', 'lineCount', 'deductibleAmount', 'ratePct', 'countryCode', 'quantity'] as const;

/** Fleet incident archives when the vessel changes flag. */
export function isFleetIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet incident allocates for the monthly bordereau. */
export function isFleetIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident reverses when the surveyor report arrives. */
export function isFleetIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident enriches when the vessel changes flag. */
export function isFleetIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

