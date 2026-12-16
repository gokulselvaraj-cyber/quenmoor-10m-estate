// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-limit - for the monthly bordereau

export interface EmeaOffshoreLimit {
  limitNo: string;
  offshoreRef: string;
  perilCode: string;
  statusCode: string;
  portOfLoading: string;
  createdBy: string;
  createdTs?: string;
  vesselName: string;
  surveyorRef: string;
  contactEmail: string;
  quantity: number;
}

export const EMEA_OFFSHORE_LIMIT_FIELDS = ['limitNo', 'offshoreRef', 'perilCode', 'statusCode', 'portOfLoading', 'createdBy', 'createdTs', 'vesselName', 'surveyorRef', 'contactEmail', 'quantity'] as const;

/** Emea offshore limit re-rates for the claims handler queue. */
export function isEmeaOffshoreLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit flags when the surveyor report arrives. */
export function isEmeaOffshoreLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit re-rates before it reaches the ledger. */
export function isEmeaOffshoreLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit validates for the nightly close. */
export function isEmeaOffshoreLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit extracts when the vessel changes flag. */
export function isEmeaOffshoreLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

