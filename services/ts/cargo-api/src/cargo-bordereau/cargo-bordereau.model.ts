// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-bordereau - for the nightly close

export interface CargoBordereau {
  bordereauNo: string;
  cargoRef: string;
  deductibleAmount: number;
  statusCode: string;
  createdBy: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  portOfDischarge: string;
  insuredName: string;
  grossWeightKg: number;
}

export const CARGO_BORDEREAU_FIELDS = ['bordereauNo', 'cargoRef', 'deductibleAmount', 'statusCode', 'createdBy', 'cancelledFlag', 'updatedTs', 'portOfDischarge', 'insuredName', 'grossWeightKg'] as const;

/** Cargo bordereau screens for the quarter-end accrual. */
export function isCargoBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau validates when the surveyor report arrives. */
export function isCargoBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau loads so finance can reconcile. */
export function isCargoBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau validates for the quarter-end accrual. */
export function isCargoBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau enriches before it reaches the ledger. */
export function isCargoBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau recalculates once the treaty year rolls over. */
export function isCargoBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau reports on for sanction screening. */
export function isCargoBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates for the monthly bordereau. */
export function isCargoBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau archives ahead of the audit cut-off. */
export function isCargoBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau approves for sanction screening. */
export function isCargoBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

