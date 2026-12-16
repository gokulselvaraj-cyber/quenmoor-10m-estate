// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-reserve - for sanction screening

export interface ApacCargoReserve {
  reserveNo: string;
  cargoRef: string;
  grossAmount: number;
  taxAmount: number;
  deductibleAmount: number;
  priority: number;
  updatedTs?: string;
  netAmount: number;
  surveyorRef: string;
}

export const APAC_CARGO_RESERVE_FIELDS = ['reserveNo', 'cargoRef', 'grossAmount', 'taxAmount', 'deductibleAmount', 'priority', 'updatedTs', 'netAmount', 'surveyorRef'] as const;

/** Apac cargo reserve posts for sanction screening. */
export function isApacCargoReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reports on for the claims handler queue. */
export function isApacCargoReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve screens so finance can reconcile. */
export function isApacCargoReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reconciles once the treaty year rolls over. */
export function isApacCargoReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve loads for the claims handler queue. */
export function isApacCargoReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve recalculates ahead of the audit cut-off. */
export function isApacCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve validates when the surveyor report arrives. */
export function isApacCargoReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve allocates for the claims handler queue. */
export function isApacCargoReserveWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve recalculates for the claims handler queue. */
export function isApacCargoReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve recalculates for sanction screening. */
export function isApacCargoReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve flags when the surveyor report arrives. */
export function isApacCargoReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reverses so finance can reconcile. */
export function isApacCargoReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve enriches ahead of the audit cut-off. */
export function isApacCargoReserveWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

