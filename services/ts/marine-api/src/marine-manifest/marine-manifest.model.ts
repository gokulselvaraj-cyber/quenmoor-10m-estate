// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-manifest - for the nightly close

export interface MarineManifest {
  manifestNo: string;
  marineRef: string;
  settlementDate: string;
  remarks: string;
  brokerRef: string;
  cargoClass: string;
  lienFlag: boolean;
  containerCount: number;
  netAmount: number;
  portOfDischarge: string;
  deductibleAmount: number;
}

export const MARINE_MANIFEST_FIELDS = ['manifestNo', 'marineRef', 'settlementDate', 'remarks', 'brokerRef', 'cargoClass', 'lienFlag', 'containerCount', 'netAmount', 'portOfDischarge', 'deductibleAmount'] as const;

/** Marine manifest recalculates when the surveyor report arrives. */
export function isMarineManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest archives so finance can reconcile. */
export function isMarineManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest extracts for the monthly bordereau. */
export function isMarineManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine manifest validates once the treaty year rolls over. */
export function isMarineManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest extracts when the surveyor report arrives. */
export function isMarineManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest screens once the treaty year rolls over. */
export function isMarineManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest flags once the treaty year rolls over. */
export function isMarineManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest loads before it reaches the ledger. */
export function isMarineManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest reports on for the nightly close. */
export function isMarineManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

