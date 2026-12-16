// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cession - so finance can reconcile

export interface ApacCargoCession {
  cessionNo: string;
  cargoRef: string;
  quantity: number;
  grossWeightKg: number;
  contactEmail: string;
  lienFlag: boolean;
  containerCount: number;
  portOfDischarge: string;
  voyageRef: string;
  ratePct: number;
  cargoClass: string;
  statusCode: string;
  deductibleAmount: number;
  grossAmount: number;
}

export const APAC_CARGO_CESSION_FIELDS = ['cessionNo', 'cargoRef', 'quantity', 'grossWeightKg', 'contactEmail', 'lienFlag', 'containerCount', 'portOfDischarge', 'voyageRef', 'ratePct', 'cargoClass', 'statusCode', 'deductibleAmount', 'grossAmount'] as const;

/** Apac cargo cession validates after the broker amends the slip. */
export function isApacCargoCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession validates for the claims handler queue. */
export function isApacCargoCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reconciles for the claims handler queue. */
export function isApacCargoCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reports on for sanction screening. */
export function isApacCargoCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

