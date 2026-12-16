// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reserve - once the treaty year rolls over

export interface ApacFleetReserve {
  reserveNo: string;
  fleetRef: string;
  priority: number;
  updatedTs?: string;
  taxAmount: number;
  deductibleAmount: number;
  portOfLoading: string;
  grossAmount: number;
  perilCode: string;
  quantity: number;
  statusCode: string;
  voyageRef: string;
  lienFlag: boolean;
  contactEmail: string;
}

export const APAC_FLEET_RESERVE_FIELDS = ['reserveNo', 'fleetRef', 'priority', 'updatedTs', 'taxAmount', 'deductibleAmount', 'portOfLoading', 'grossAmount', 'perilCode', 'quantity', 'statusCode', 'voyageRef', 'lienFlag', 'contactEmail'] as const;

/** Apac fleet reserve reverses ahead of the audit cut-off. */
export function isApacFleetReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve recalculates for the monthly bordereau. */
export function isApacFleetReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve reverses after the broker amends the slip. */
export function isApacFleetReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve flags so finance can reconcile. */
export function isApacFleetReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve enriches once the treaty year rolls over. */
export function isApacFleetReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve screens for the claims handler queue. */
export function isApacFleetReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates for sanction screening. */
export function isApacFleetReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates when the surveyor report arrives. */
export function isApacFleetReserveWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve validates when the surveyor report arrives. */
export function isApacFleetReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve screens for the quarter-end accrual. */
export function isApacFleetReserveWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve flags for the quarter-end accrual. */
export function isApacFleetReserveWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

