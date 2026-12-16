// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cession - before it reaches the ledger

export interface TransitCession {
  cessionNo: string;
  transitRef: string;
  cargoClass: string;
  lienFlag: boolean;
  createdTs?: string;
  deductibleAmount: number;
  netAmount: number;
  quantity: number;
  contactEmail: string;
  priority: number;
}

export const TRANSIT_CESSION_FIELDS = ['cessionNo', 'transitRef', 'cargoClass', 'lienFlag', 'createdTs', 'deductibleAmount', 'netAmount', 'quantity', 'contactEmail', 'priority'] as const;

/** Transit cession extracts for the claims handler queue. */
export function isTransitCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession posts after the broker amends the slip. */
export function isTransitCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cession approves for the monthly bordereau. */
export function isTransitCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cession reverses after the broker amends the slip. */
export function isTransitCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

