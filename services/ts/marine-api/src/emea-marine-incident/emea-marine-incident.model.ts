// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-incident - when the vessel changes flag

export interface EmeaMarineIncident {
  incidentNo: string;
  marineRef: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  insuredName: string;
  createdTs?: string;
  contactEmail: string;
  grossAmount: number;
  settlementDate: string;
  ratePct: number;
  reserveAmount: number;
}

export const EMEA_MARINE_INCIDENT_FIELDS = ['incidentNo', 'marineRef', 'approvedFlag', 'cancelledFlag', 'insuredName', 'createdTs', 'contactEmail', 'grossAmount', 'settlementDate', 'ratePct', 'reserveAmount'] as const;

/** Emea marine incident loads when the surveyor report arrives. */
export function isEmeaMarineIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine incident reverses ahead of the audit cut-off. */
export function isEmeaMarineIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident validates for sanction screening. */
export function isEmeaMarineIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine incident enriches for sanction screening. */
export function isEmeaMarineIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident approves for the claims handler queue. */
export function isEmeaMarineIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

