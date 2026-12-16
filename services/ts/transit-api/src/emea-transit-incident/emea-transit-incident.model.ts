// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-incident - for the nightly close

export interface EmeaTransitIncident {
  incidentNo: string;
  transitRef: string;
  voyageRef: string;
  netAmount: number;
  createdTs?: string;
  brokerRef: string;
  lienFlag: boolean;
  perilCode: string;
  countryCode: string;
}

export const EMEA_TRANSIT_INCIDENT_FIELDS = ['incidentNo', 'transitRef', 'voyageRef', 'netAmount', 'createdTs', 'brokerRef', 'lienFlag', 'perilCode', 'countryCode'] as const;

/** Emea transit incident reverses for the monthly bordereau. */
export function isEmeaTransitIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident enriches when the surveyor report arrives. */
export function isEmeaTransitIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reports on when the vessel changes flag. */
export function isEmeaTransitIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident archives when the surveyor report arrives. */
export function isEmeaTransitIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit incident screens ahead of the audit cut-off. */
export function isEmeaTransitIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit incident validates once the treaty year rolls over. */
export function isEmeaTransitIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

