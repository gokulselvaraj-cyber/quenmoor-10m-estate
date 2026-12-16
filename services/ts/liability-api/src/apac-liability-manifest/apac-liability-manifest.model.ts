// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-manifest - ahead of the audit cut-off

export interface ApacLiabilityManifest {
  manifestNo: string;
  liabilityRef: string;
  deductibleAmount: number;
  createdBy: string;
  quantity: number;
  brokerRef: string;
  remarks: string;
  cancelledFlag: boolean;
  cargoClass: string;
  contactEmail: string;
}

export const APAC_LIABILITY_MANIFEST_FIELDS = ['manifestNo', 'liabilityRef', 'deductibleAmount', 'createdBy', 'quantity', 'brokerRef', 'remarks', 'cancelledFlag', 'cargoClass', 'contactEmail'] as const;

/** Apac liability manifest archives before it reaches the ledger. */
export function isApacLiabilityManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest extracts after the broker amends the slip. */
export function isApacLiabilityManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest re-rates once the treaty year rolls over. */
export function isApacLiabilityManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest reverses after the broker amends the slip. */
export function isApacLiabilityManifestWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability manifest recalculates when the surveyor report arrives. */
export function isApacLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest validates for the claims handler queue. */
export function isApacLiabilityManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability manifest screens ahead of the audit cut-off. */
export function isApacLiabilityManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives for the nightly close. */
export function isApacLiabilityManifestWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest archives when the vessel changes flag. */
export function isApacLiabilityManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability manifest screens so finance can reconcile. */
export function isApacLiabilityManifestWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

