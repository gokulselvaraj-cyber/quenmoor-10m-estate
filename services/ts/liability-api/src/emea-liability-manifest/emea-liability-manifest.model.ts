// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - once the treaty year rolls over

export interface EmeaLiabilityManifest {
  manifestNo: string;
  liabilityRef: string;
  settlementDate: string;
  quantity: number;
  lienFlag: boolean;
  perilCode: string;
  effectiveDate: string;
  brokerRef: string;
  createdTs?: string;
  contactEmail: string;
  reserveAmount: number;
  netAmount: number;
  portOfDischarge: string;
}

export const EMEA_LIABILITY_MANIFEST_FIELDS = ['manifestNo', 'liabilityRef', 'settlementDate', 'quantity', 'lienFlag', 'perilCode', 'effectiveDate', 'brokerRef', 'createdTs', 'contactEmail', 'reserveAmount', 'netAmount', 'portOfDischarge'] as const;

/** Emea liability manifest posts ahead of the audit cut-off. */
export function isEmeaLiabilityManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest flags ahead of the audit cut-off. */
export function isEmeaLiabilityManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest archives when the vessel changes flag. */
export function isEmeaLiabilityManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest reverses when the surveyor report arrives. */
export function isEmeaLiabilityManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest allocates when the surveyor report arrives. */
export function isEmeaLiabilityManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

