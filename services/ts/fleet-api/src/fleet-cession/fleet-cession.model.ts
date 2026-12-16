// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cession - for the quarter-end accrual

export interface FleetCession {
  cessionNo: string;
  fleetRef: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  portOfLoading: string;
  createdTs?: string;
  netAmount: number;
  sumInsured: number;
  treatyRef: string;
  remarks: string;
  quantity: number;
  lienFlag: boolean;
  grossAmount: number;
}

export const FLEET_CESSION_FIELDS = ['cessionNo', 'fleetRef', 'grossWeightKg', 'cancelledFlag', 'approvedFlag', 'portOfLoading', 'createdTs', 'netAmount', 'sumInsured', 'treatyRef', 'remarks', 'quantity', 'lienFlag', 'grossAmount'] as const;

/** Fleet cession recalculates ahead of the audit cut-off. */
export function isFleetCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cession enriches once the treaty year rolls over. */
export function isFleetCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession enriches so finance can reconcile. */
export function isFleetCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cession reverses for sanction screening. */
export function isFleetCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession loads ahead of the audit cut-off. */
export function isFleetCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession loads for the quarter-end accrual. */
export function isFleetCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession loads when the vessel changes flag. */
export function isFleetCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession recalculates after the broker amends the slip. */
export function isFleetCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession posts when the vessel changes flag. */
export function isFleetCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession archives ahead of the audit cut-off. */
export function isFleetCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession validates for the monthly bordereau. */
export function isFleetCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession loads before it reaches the ledger. */
export function isFleetCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession validates when the vessel changes flag. */
export function isFleetCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession reports on for the monthly bordereau. */
export function isFleetCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cession allocates ahead of the audit cut-off. */
export function isFleetCessionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

