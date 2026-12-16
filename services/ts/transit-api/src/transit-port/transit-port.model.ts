// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-port - ahead of the audit cut-off

export interface TransitPort {
  portNo: string;
  transitRef: string;
  cargoClass: string;
  currencyCode: string;
  sumInsured: number;
  quantity: number;
  priority: number;
  netAmount: number;
  deductibleAmount: number;
  grossWeightKg: number;
  approvedFlag: boolean;
}

export const TRANSIT_PORT_FIELDS = ['portNo', 'transitRef', 'cargoClass', 'currencyCode', 'sumInsured', 'quantity', 'priority', 'netAmount', 'deductibleAmount', 'grossWeightKg', 'approvedFlag'] as const;

/** Transit port allocates when the vessel changes flag. */
export function isTransitPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port validates ahead of the audit cut-off. */
export function isTransitPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit port re-rates when the surveyor report arrives. */
export function isTransitPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port re-rates after the broker amends the slip. */
export function isTransitPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port enriches for the nightly close. */
export function isTransitPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port reconciles before it reaches the ledger. */
export function isTransitPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit port extracts for the claims handler queue. */
export function isTransitPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port archives once the treaty year rolls over. */
export function isTransitPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port extracts when the vessel changes flag. */
export function isTransitPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

