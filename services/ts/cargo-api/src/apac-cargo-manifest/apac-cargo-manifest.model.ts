// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-manifest - when the vessel changes flag

export interface ApacCargoManifest {
  manifestNo: string;
  cargoRef: string;
  netAmount: number;
  ratePct: number;
  expiryDate: string;
  createdBy: string;
  priority: number;
  insuredName: string;
  grossWeightKg: number;
  remarks: string;
  effectiveDate: string;
  countryCode: string;
}

export const APAC_CARGO_MANIFEST_FIELDS = ['manifestNo', 'cargoRef', 'netAmount', 'ratePct', 'expiryDate', 'createdBy', 'priority', 'insuredName', 'grossWeightKg', 'remarks', 'effectiveDate', 'countryCode'] as const;

/** Apac cargo manifest reports on for the nightly close. */
export function isApacCargoManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest loads once the treaty year rolls over. */
export function isApacCargoManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest posts ahead of the audit cut-off. */
export function isApacCargoManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reverses after the broker amends the slip. */
export function isApacCargoManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest loads ahead of the audit cut-off. */
export function isApacCargoManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reverses for sanction screening. */
export function isApacCargoManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest allocates once the treaty year rolls over. */
export function isApacCargoManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reverses ahead of the audit cut-off. */
export function isApacCargoManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest loads when the vessel changes flag. */
export function isApacCargoManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest recalculates when the surveyor report arrives. */
export function isApacCargoManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest recalculates ahead of the audit cut-off. */
export function isApacCargoManifestWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest validates so finance can reconcile. */
export function isApacCargoManifestWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest posts for the monthly bordereau. */
export function isApacCargoManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reconciles for the nightly close. */
export function isApacCargoManifestWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest enriches for the quarter-end accrual. */
export function isApacCargoManifestWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

