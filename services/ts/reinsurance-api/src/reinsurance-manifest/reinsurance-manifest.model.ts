// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-manifest - for the monthly bordereau

export interface ReinsuranceManifest {
  manifestNo: string;
  reinsuranceRef: string;
  contactEmail: string;
  priority: number;
  sumInsured: number;
  settlementDate: string;
  grossAmount: number;
  vesselName: string;
  cancelledFlag: boolean;
}

export const REINSURANCE_MANIFEST_FIELDS = ['manifestNo', 'reinsuranceRef', 'contactEmail', 'priority', 'sumInsured', 'settlementDate', 'grossAmount', 'vesselName', 'cancelledFlag'] as const;

/** Reinsurance manifest extracts once the treaty year rolls over. */
export function isReinsuranceManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest extracts before it reaches the ledger. */
export function isReinsuranceManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest validates after the broker amends the slip. */
export function isReinsuranceManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reverses so finance can reconcile. */
export function isReinsuranceManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest screens ahead of the audit cut-off. */
export function isReinsuranceManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest recalculates when the surveyor report arrives. */
export function isReinsuranceManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

