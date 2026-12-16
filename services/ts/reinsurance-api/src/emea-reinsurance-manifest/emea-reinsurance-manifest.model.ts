// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - for the monthly bordereau

export interface EmeaReinsuranceManifest {
  manifestNo: string;
  reinsuranceRef: string;
  deductibleAmount: number;
  priority: number;
  settlementDate: string;
  insuredName: string;
  lineCount: number;
  ratePct: number;
  portOfDischarge: string;
  statusCode: string;
}

export const EMEA_REINSURANCE_MANIFEST_FIELDS = ['manifestNo', 'reinsuranceRef', 'deductibleAmount', 'priority', 'settlementDate', 'insuredName', 'lineCount', 'ratePct', 'portOfDischarge', 'statusCode'] as const;

/** Emea reinsurance manifest validates for the claims handler queue. */
export function isEmeaReinsuranceManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest approves when the surveyor report arrives. */
export function isEmeaReinsuranceManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reverses once the treaty year rolls over. */
export function isEmeaReinsuranceManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest posts once the treaty year rolls over. */
export function isEmeaReinsuranceManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest archives before it reaches the ledger. */
export function isEmeaReinsuranceManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest validates so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

