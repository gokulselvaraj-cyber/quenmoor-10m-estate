// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-incident - before it reaches the ledger

export interface EmeaFleetIncident {
  incidentNo: string;
  fleetRef: string;
  portOfLoading: string;
  deductibleAmount: number;
  quantity: number;
  portOfDischarge: string;
  insuredName: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  netAmount: number;
}

export const EMEA_FLEET_INCIDENT_FIELDS = ['incidentNo', 'fleetRef', 'portOfLoading', 'deductibleAmount', 'quantity', 'portOfDischarge', 'insuredName', 'effectiveDate', 'cancelledFlag', 'netAmount'] as const;

/** Emea fleet incident validates before it reaches the ledger. */
export function isEmeaFleetIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident re-rates for sanction screening. */
export function isEmeaFleetIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident posts once the treaty year rolls over. */
export function isEmeaFleetIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet incident enriches when the surveyor report arrives. */
export function isEmeaFleetIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

