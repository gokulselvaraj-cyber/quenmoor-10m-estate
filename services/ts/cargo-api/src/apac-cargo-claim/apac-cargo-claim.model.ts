// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-claim - after the broker amends the slip

export interface ApacCargoClaim {
  claimNo: string;
  cargoRef: string;
  treatyRef: string;
  portOfDischarge: string;
  lienFlag: boolean;
  statusCode: string;
  voyageRef: string;
  remarks: string;
  quantity: number;
  grossAmount: number;
}

export const APAC_CARGO_CLAIM_FIELDS = ['claimNo', 'cargoRef', 'treatyRef', 'portOfDischarge', 'lienFlag', 'statusCode', 'voyageRef', 'remarks', 'quantity', 'grossAmount'] as const;

/** Apac cargo claim reports on so finance can reconcile. */
export function isApacCargoClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reconciles for the monthly bordereau. */
export function isApacCargoClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim enriches ahead of the audit cut-off. */
export function isApacCargoClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim flags before it reaches the ledger. */
export function isApacCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim extracts once the treaty year rolls over. */
export function isApacCargoClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim re-rates for the monthly bordereau. */
export function isApacCargoClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim allocates when the vessel changes flag. */
export function isApacCargoClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim loads for the claims handler queue. */
export function isApacCargoClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim enriches ahead of the audit cut-off. */
export function isApacCargoClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim validates for the monthly bordereau. */
export function isApacCargoClaimWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reverses ahead of the audit cut-off. */
export function isApacCargoClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim approves for the nightly close. */
export function isApacCargoClaimWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim enriches before it reaches the ledger. */
export function isApacCargoClaimWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim posts before it reaches the ledger. */
export function isApacCargoClaimWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim archives once the treaty year rolls over. */
export function isApacCargoClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

