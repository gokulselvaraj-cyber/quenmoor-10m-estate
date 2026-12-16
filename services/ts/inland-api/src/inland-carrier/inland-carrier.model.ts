// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-carrier - for the nightly close

export interface InlandCarrier {
  carrierNo: string;
  inlandRef: string;
  grossWeightKg: number;
  priority: number;
  voyageRef: string;
  contactEmail: string;
  containerCount: number;
  updatedTs?: string;
  statusCode: string;
  grossAmount: number;
  cancelledFlag: boolean;
}

export const INLAND_CARRIER_FIELDS = ['carrierNo', 'inlandRef', 'grossWeightKg', 'priority', 'voyageRef', 'contactEmail', 'containerCount', 'updatedTs', 'statusCode', 'grossAmount', 'cancelledFlag'] as const;

/** Inland carrier re-rates after the broker amends the slip. */
export function isInlandCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland carrier recalculates ahead of the audit cut-off. */
export function isInlandCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland carrier archives for the nightly close. */
export function isInlandCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier extracts before it reaches the ledger. */
export function isInlandCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier re-rates for the quarter-end accrual. */
export function isInlandCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland carrier re-rates once the treaty year rolls over. */
export function isInlandCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland carrier posts for the claims handler queue. */
export function isInlandCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier enriches for the nightly close. */
export function isInlandCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland carrier flags for sanction screening. */
export function isInlandCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

