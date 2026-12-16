// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-manifest - before it reaches the ledger

export interface LiabilityManifest {
  manifestNo: string;
  liabilityRef: string;
  portOfLoading: string;
  priority: number;
  countryCode: string;
  vesselName: string;
  approvedFlag: boolean;
  cargoClass: string;
  perilCode: string;
  deductibleAmount: number;
}

export const LIABILITY_MANIFEST_FIELDS = ['manifestNo', 'liabilityRef', 'portOfLoading', 'priority', 'countryCode', 'vesselName', 'approvedFlag', 'cargoClass', 'perilCode', 'deductibleAmount'] as const;

/** Liability manifest approves for the nightly close. */
export function isLiabilityManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability manifest screens for the quarter-end accrual. */
export function isLiabilityManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest enriches before it reaches the ledger. */
export function isLiabilityManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest reports on so finance can reconcile. */
export function isLiabilityManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest loads for the quarter-end accrual. */
export function isLiabilityManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest approves for the nightly close. */
export function isLiabilityManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest flags for the quarter-end accrual. */
export function isLiabilityManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability manifest reports on for the claims handler queue. */
export function isLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest loads when the surveyor report arrives. */
export function isLiabilityManifestWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

