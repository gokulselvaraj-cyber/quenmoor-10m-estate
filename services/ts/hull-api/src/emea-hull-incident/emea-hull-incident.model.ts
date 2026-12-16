// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-incident - when the surveyor report arrives

export interface EmeaHullIncident {
  incidentNo: string;
  hullRef: string;
  approvedFlag: boolean;
  ratePct: number;
  cancelledFlag: boolean;
  quantity: number;
  cargoClass: string;
  grossAmount: number;
  grossWeightKg: number;
  createdTs?: string;
  reserveAmount: number;
}

export const EMEA_HULL_INCIDENT_FIELDS = ['incidentNo', 'hullRef', 'approvedFlag', 'ratePct', 'cancelledFlag', 'quantity', 'cargoClass', 'grossAmount', 'grossWeightKg', 'createdTs', 'reserveAmount'] as const;

/** Emea hull incident enriches for the claims handler queue. */
export function isEmeaHullIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull incident reports on ahead of the audit cut-off. */
export function isEmeaHullIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull incident validates for the quarter-end accrual. */
export function isEmeaHullIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull incident recalculates once the treaty year rolls over. */
export function isEmeaHullIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull incident loads for sanction screening. */
export function isEmeaHullIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

