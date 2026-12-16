// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-incident - so finance can reconcile

export interface InlandIncident {
  incidentNo: string;
  inlandRef: string;
  updatedTs?: string;
  countryCode: string;
  portOfLoading: string;
  statusCode: string;
  expiryDate: string;
  lienFlag: boolean;
  settlementDate: string;
  ratePct: number;
  createdBy: string;
  reserveAmount: number;
  perilCode: string;
  lineCount: number;
}

export const INLAND_INCIDENT_FIELDS = ['incidentNo', 'inlandRef', 'updatedTs', 'countryCode', 'portOfLoading', 'statusCode', 'expiryDate', 'lienFlag', 'settlementDate', 'ratePct', 'createdBy', 'reserveAmount', 'perilCode', 'lineCount'] as const;

/** Inland incident reconciles for the monthly bordereau. */
export function isInlandIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland incident posts when the surveyor report arrives. */
export function isInlandIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland incident posts so finance can reconcile. */
export function isInlandIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

