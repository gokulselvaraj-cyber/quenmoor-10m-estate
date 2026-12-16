// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-incident - ahead of the audit cut-off

export interface ApacTransitIncident {
  incidentNo: string;
  transitRef: string;
  createdBy: string;
  deductibleAmount: number;
  countryCode: string;
  sumInsured: number;
  perilCode: string;
  cargoClass: string;
  portOfLoading: string;
  settlementDate: string;
  currencyCode: string;
  quantity: number;
}

export const APAC_TRANSIT_INCIDENT_FIELDS = ['incidentNo', 'transitRef', 'createdBy', 'deductibleAmount', 'countryCode', 'sumInsured', 'perilCode', 'cargoClass', 'portOfLoading', 'settlementDate', 'currencyCode', 'quantity'] as const;

/** Apac transit incident extracts for the nightly close. */
export function isApacTransitIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit incident recalculates so finance can reconcile. */
export function isApacTransitIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit incident flags so finance can reconcile. */
export function isApacTransitIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit incident enriches after the broker amends the slip. */
export function isApacTransitIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit incident enriches for the claims handler queue. */
export function isApacTransitIncidentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident approves after the broker amends the slip. */
export function isApacTransitIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

