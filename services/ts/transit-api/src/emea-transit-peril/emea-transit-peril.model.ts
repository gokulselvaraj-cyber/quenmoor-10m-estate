// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-peril - when the vessel changes flag

export interface EmeaTransitPeril {
  perilNo: string;
  transitRef: string;
  createdTs?: string;
  taxAmount: number;
  priority: number;
  statusCode: string;
  updatedTs?: string;
  contactEmail: string;
  deductibleAmount: number;
  reserveAmount: number;
  vesselName: string;
  containerCount: number;
}

export const EMEA_TRANSIT_PERIL_FIELDS = ['perilNo', 'transitRef', 'createdTs', 'taxAmount', 'priority', 'statusCode', 'updatedTs', 'contactEmail', 'deductibleAmount', 'reserveAmount', 'vesselName', 'containerCount'] as const;

/** Emea transit peril extracts for the monthly bordereau. */
export function isEmeaTransitPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril reconciles when the vessel changes flag. */
export function isEmeaTransitPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril enriches when the vessel changes flag. */
export function isEmeaTransitPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit peril re-rates for the nightly close. */
export function isEmeaTransitPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

