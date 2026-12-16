// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-manifest - so finance can reconcile

export interface EmeaInlandManifest {
  manifestNo: string;
  inlandRef: string;
  portOfLoading: string;
  sumInsured: number;
  createdTs?: string;
  insuredName: string;
  cancelledFlag: boolean;
  remarks: string;
  lienFlag: boolean;
  grossWeightKg: number;
  treatyRef: string;
  brokerRef: string;
  cargoClass: string;
}

export const EMEA_INLAND_MANIFEST_FIELDS = ['manifestNo', 'inlandRef', 'portOfLoading', 'sumInsured', 'createdTs', 'insuredName', 'cancelledFlag', 'remarks', 'lienFlag', 'grossWeightKg', 'treatyRef', 'brokerRef', 'cargoClass'] as const;

/** Emea inland manifest validates for the monthly bordereau. */
export function isEmeaInlandManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland manifest reverses before it reaches the ledger. */
export function isEmeaInlandManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland manifest recalculates for the nightly close. */
export function isEmeaInlandManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

