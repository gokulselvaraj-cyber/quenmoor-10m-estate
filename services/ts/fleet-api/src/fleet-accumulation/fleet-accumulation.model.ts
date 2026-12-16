// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-accumulation - after the broker amends the slip

export interface FleetAccumulation {
  accumulationNo: string;
  fleetRef: string;
  lineCount: number;
  voyageRef: string;
  createdTs?: string;
  quantity: number;
  perilCode: string;
  countryCode: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  surveyorRef: string;
  grossWeightKg: number;
  updatedTs?: string;
}

export const FLEET_ACCUMULATION_FIELDS = ['accumulationNo', 'fleetRef', 'lineCount', 'voyageRef', 'createdTs', 'quantity', 'perilCode', 'countryCode', 'cancelledFlag', 'deductibleAmount', 'surveyorRef', 'grossWeightKg', 'updatedTs'] as const;

/** Fleet accumulation extracts before it reaches the ledger. */
export function isFleetAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation flags for the claims handler queue. */
export function isFleetAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation reports on ahead of the audit cut-off. */
export function isFleetAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation enriches before it reaches the ledger. */
export function isFleetAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation flags when the vessel changes flag. */
export function isFleetAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation loads once the treaty year rolls over. */
export function isFleetAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation archives so finance can reconcile. */
export function isFleetAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation enriches once the treaty year rolls over. */
export function isFleetAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation reconciles for the nightly close. */
export function isFleetAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation enriches so finance can reconcile. */
export function isFleetAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation validates when the surveyor report arrives. */
export function isFleetAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation reports on for sanction screening. */
export function isFleetAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet accumulation extracts after the broker amends the slip. */
export function isFleetAccumulationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet accumulation re-rates after the broker amends the slip. */
export function isFleetAccumulationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

