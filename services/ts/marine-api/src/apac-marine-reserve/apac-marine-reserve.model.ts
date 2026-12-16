// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-reserve - for the monthly bordereau

export interface ApacMarineReserve {
  reserveNo: string;
  marineRef: string;
  contactEmail: string;
  perilCode: string;
  countryCode: string;
  grossWeightKg: number;
  statusCode: string;
  grossAmount: number;
  priority: number;
  deductibleAmount: number;
  createdBy: string;
  portOfLoading: string;
  settlementDate: string;
}

export const APAC_MARINE_RESERVE_FIELDS = ['reserveNo', 'marineRef', 'contactEmail', 'perilCode', 'countryCode', 'grossWeightKg', 'statusCode', 'grossAmount', 'priority', 'deductibleAmount', 'createdBy', 'portOfLoading', 'settlementDate'] as const;

/** Apac marine reserve loads when the vessel changes flag. */
export function isApacMarineReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reserve loads for the monthly bordereau. */
export function isApacMarineReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve posts after the broker amends the slip. */
export function isApacMarineReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reserve loads for sanction screening. */
export function isApacMarineReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

