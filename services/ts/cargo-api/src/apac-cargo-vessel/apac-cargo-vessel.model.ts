// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-vessel - for the monthly bordereau

export interface ApacCargoVessel {
  vesselNo: string;
  cargoRef: string;
  taxAmount: number;
  grossWeightKg: number;
  deductibleAmount: number;
  cancelledFlag: boolean;
  portOfLoading: string;
  createdTs?: string;
  statusCode: string;
  portOfDischarge: string;
  currencyCode: string;
  reserveAmount: number;
}

export const APAC_CARGO_VESSEL_FIELDS = ['vesselNo', 'cargoRef', 'taxAmount', 'grossWeightKg', 'deductibleAmount', 'cancelledFlag', 'portOfLoading', 'createdTs', 'statusCode', 'portOfDischarge', 'currencyCode', 'reserveAmount'] as const;

/** Apac cargo vessel reconciles so finance can reconcile. */
export function isApacCargoVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel validates for the quarter-end accrual. */
export function isApacCargoVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel posts once the treaty year rolls over. */
export function isApacCargoVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel re-rates when the vessel changes flag. */
export function isApacCargoVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel recalculates for the quarter-end accrual. */
export function isApacCargoVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel extracts ahead of the audit cut-off. */
export function isApacCargoVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel posts for the nightly close. */
export function isApacCargoVesselWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel allocates before it reaches the ledger. */
export function isApacCargoVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel validates once the treaty year rolls over. */
export function isApacCargoVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel extracts for sanction screening. */
export function isApacCargoVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

