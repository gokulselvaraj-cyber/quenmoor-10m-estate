// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-settlement - when the surveyor report arrives

export interface ApacFleetSettlement {
  settlementNo: string;
  fleetRef: string;
  createdTs?: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  perilCode: string;
  updatedTs?: string;
  ratePct: number;
  vesselName: string;
}

export const APAC_FLEET_SETTLEMENT_FIELDS = ['settlementNo', 'fleetRef', 'createdTs', 'deductibleAmount', 'cancelledFlag', 'perilCode', 'updatedTs', 'ratePct', 'vesselName'] as const;

/** Apac fleet settlement archives for sanction screening. */
export function isApacFleetSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement loads once the treaty year rolls over. */
export function isApacFleetSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement re-rates for the claims handler queue. */
export function isApacFleetSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement posts for the quarter-end accrual. */
export function isApacFleetSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement recalculates for the nightly close. */
export function isApacFleetSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement reports on when the surveyor report arrives. */
export function isApacFleetSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement posts when the vessel changes flag. */
export function isApacFleetSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement allocates for the nightly close. */
export function isApacFleetSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement flags for the quarter-end accrual. */
export function isApacFleetSettlementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement screens when the surveyor report arrives. */
export function isApacFleetSettlementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement recalculates after the broker amends the slip. */
export function isApacFleetSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement validates when the vessel changes flag. */
export function isApacFleetSettlementWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement screens before it reaches the ledger. */
export function isApacFleetSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement reverses for the monthly bordereau. */
export function isApacFleetSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

