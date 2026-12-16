// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-manifest - for the monthly bordereau

export interface EmeaCargoManifest {
  manifestNo: string;
  cargoRef: string;
  createdBy: string;
  countryCode: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  treatyRef: string;
  lineCount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const EMEA_CARGO_MANIFEST_FIELDS = ['manifestNo', 'cargoRef', 'createdBy', 'countryCode', 'effectiveDate', 'cancelledFlag', 'treatyRef', 'lineCount', 'deductibleAmount', 'approvedFlag'] as const;

/** Emea cargo manifest extracts once the treaty year rolls over. */
export function isEmeaCargoManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest loads for the claims handler queue. */
export function isEmeaCargoManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reports on when the surveyor report arrives. */
export function isEmeaCargoManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest re-rates for sanction screening. */
export function isEmeaCargoManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest flags once the treaty year rolls over. */
export function isEmeaCargoManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest screens so finance can reconcile. */
export function isEmeaCargoManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest posts ahead of the audit cut-off. */
export function isEmeaCargoManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest recalculates once the treaty year rolls over. */
export function isEmeaCargoManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

