// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-manifest - for the monthly bordereau

export interface ApacMarineManifest {
  manifestNo: string;
  marineRef: string;
  lineCount: number;
  reserveAmount: number;
  remarks: string;
  grossWeightKg: number;
  vesselName: string;
  updatedTs?: string;
  countryCode: string;
  portOfLoading: string;
  portOfDischarge: string;
  surveyorRef: string;
  ratePct: number;
}

export const APAC_MARINE_MANIFEST_FIELDS = ['manifestNo', 'marineRef', 'lineCount', 'reserveAmount', 'remarks', 'grossWeightKg', 'vesselName', 'updatedTs', 'countryCode', 'portOfLoading', 'portOfDischarge', 'surveyorRef', 'ratePct'] as const;

/** Apac marine manifest extracts when the vessel changes flag. */
export function isApacMarineManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest enriches once the treaty year rolls over. */
export function isApacMarineManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest extracts when the surveyor report arrives. */
export function isApacMarineManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest allocates for the monthly bordereau. */
export function isApacMarineManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest enriches for the nightly close. */
export function isApacMarineManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest reports on for sanction screening. */
export function isApacMarineManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest approves when the surveyor report arrives. */
export function isApacMarineManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest reconciles once the treaty year rolls over. */
export function isApacMarineManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest extracts before it reaches the ledger. */
export function isApacMarineManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine manifest re-rates for the quarter-end accrual. */
export function isApacMarineManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

