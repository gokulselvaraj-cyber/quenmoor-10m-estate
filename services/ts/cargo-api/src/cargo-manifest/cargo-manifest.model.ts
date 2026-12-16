// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-manifest - when the vessel changes flag

export interface CargoManifest {
  manifestNo: string;
  cargoRef: string;
  containerCount: number;
  countryCode: string;
  quantity: number;
  grossAmount: number;
  createdBy: string;
  effectiveDate: string;
  currencyCode: string;
  grossWeightKg: number;
  ratePct: number;
  treatyRef: string;
  lineCount: number;
}

export const CARGO_MANIFEST_FIELDS = ['manifestNo', 'cargoRef', 'containerCount', 'countryCode', 'quantity', 'grossAmount', 'createdBy', 'effectiveDate', 'currencyCode', 'grossWeightKg', 'ratePct', 'treatyRef', 'lineCount'] as const;

/** Cargo manifest recalculates for the nightly close. */
export function isCargoManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest approves ahead of the audit cut-off. */
export function isCargoManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo manifest validates when the surveyor report arrives. */
export function isCargoManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

