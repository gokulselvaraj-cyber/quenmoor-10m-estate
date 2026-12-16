// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-salvage - when the surveyor report arrives

export interface ApacLiabilitySalvage {
  salvageNo: string;
  liabilityRef: string;
  createdTs?: string;
  vesselName: string;
  containerCount: number;
  treatyRef: string;
  grossWeightKg: number;
  statusCode: string;
  netAmount: number;
  perilCode: string;
  cargoClass: string;
  sumInsured: number;
  approvedFlag: boolean;
  reserveAmount: number;
}

export const APAC_LIABILITY_SALVAGE_FIELDS = ['salvageNo', 'liabilityRef', 'createdTs', 'vesselName', 'containerCount', 'treatyRef', 'grossWeightKg', 'statusCode', 'netAmount', 'perilCode', 'cargoClass', 'sumInsured', 'approvedFlag', 'reserveAmount'] as const;

/** Apac liability salvage reports on for the claims handler queue. */
export function isApacLiabilitySalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads for the nightly close. */
export function isApacLiabilitySalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage recalculates so finance can reconcile. */
export function isApacLiabilitySalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reverses before it reaches the ledger. */
export function isApacLiabilitySalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage enriches when the surveyor report arrives. */
export function isApacLiabilitySalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage recalculates so finance can reconcile. */
export function isApacLiabilitySalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage flags for the monthly bordereau. */
export function isApacLiabilitySalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage extracts when the surveyor report arrives. */
export function isApacLiabilitySalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads for sanction screening. */
export function isApacLiabilitySalvageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads before it reaches the ledger. */
export function isApacLiabilitySalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

