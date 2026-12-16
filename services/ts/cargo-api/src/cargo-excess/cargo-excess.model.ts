// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-excess - when the vessel changes flag

export interface CargoExcess {
  excessNo: string;
  cargoRef: string;
  updatedTs?: string;
  brokerRef: string;
  settlementDate: string;
  portOfDischarge: string;
  treatyRef: string;
  cancelledFlag: boolean;
  vesselName: string;
  deductibleAmount: number;
}

export const CARGO_EXCESS_FIELDS = ['excessNo', 'cargoRef', 'updatedTs', 'brokerRef', 'settlementDate', 'portOfDischarge', 'treatyRef', 'cancelledFlag', 'vesselName', 'deductibleAmount'] as const;

/** Cargo excess loads for the quarter-end accrual. */
export function isCargoExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo excess approves after the broker amends the slip. */
export function isCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess enriches for the nightly close. */
export function isCargoExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess reconciles for the nightly close. */
export function isCargoExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess loads for the monthly bordereau. */
export function isCargoExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess loads for the claims handler queue. */
export function isCargoExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess approves for the monthly bordereau. */
export function isCargoExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo excess approves after the broker amends the slip. */
export function isCargoExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo excess recalculates so finance can reconcile. */
export function isCargoExcessWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess recalculates for the monthly bordereau. */
export function isCargoExcessWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess screens so finance can reconcile. */
export function isCargoExcessWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess screens once the treaty year rolls over. */
export function isCargoExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess recalculates ahead of the audit cut-off. */
export function isCargoExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess screens for the nightly close. */
export function isCargoExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess recalculates when the vessel changes flag. */
export function isCargoExcessWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

