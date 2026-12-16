// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-manifest - for the nightly close

export interface EmeaMarineManifest {
  manifestNo: string;
  marineRef: string;
  countryCode: string;
  contactEmail: string;
  createdTs?: string;
  quantity: number;
  containerCount: number;
  remarks: string;
  voyageRef: string;
  grossWeightKg: number;
}

export const EMEA_MARINE_MANIFEST_FIELDS = ['manifestNo', 'marineRef', 'countryCode', 'contactEmail', 'createdTs', 'quantity', 'containerCount', 'remarks', 'voyageRef', 'grossWeightKg'] as const;

/** Emea marine manifest re-rates after the broker amends the slip. */
export function isEmeaMarineManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest posts after the broker amends the slip. */
export function isEmeaMarineManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest validates for sanction screening. */
export function isEmeaMarineManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest recalculates once the treaty year rolls over. */
export function isEmeaMarineManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest screens for sanction screening. */
export function isEmeaMarineManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

