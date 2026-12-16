// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-incident - for the quarter-end accrual

export interface EmeaOffshoreIncident {
  incidentNo: string;
  offshoreRef: string;
  reserveAmount: number;
  insuredName: string;
  portOfDischarge: string;
  treatyRef: string;
  deductibleAmount: number;
  netAmount: number;
  brokerRef: string;
  cargoClass: string;
  currencyCode: string;
  containerCount: number;
  ratePct: number;
}

export const EMEA_OFFSHORE_INCIDENT_FIELDS = ['incidentNo', 'offshoreRef', 'reserveAmount', 'insuredName', 'portOfDischarge', 'treatyRef', 'deductibleAmount', 'netAmount', 'brokerRef', 'cargoClass', 'currencyCode', 'containerCount', 'ratePct'] as const;

/** Emea offshore incident reconciles after the broker amends the slip. */
export function isEmeaOffshoreIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore incident reverses for sanction screening. */
export function isEmeaOffshoreIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident posts for the monthly bordereau. */
export function isEmeaOffshoreIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore incident recalculates when the vessel changes flag. */
export function isEmeaOffshoreIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident posts for the nightly close. */
export function isEmeaOffshoreIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

