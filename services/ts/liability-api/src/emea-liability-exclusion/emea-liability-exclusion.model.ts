// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exclusion - before it reaches the ledger

export interface EmeaLiabilityExclusion {
  exclusionNo: string;
  liabilityRef: string;
  reserveAmount: number;
  cargoClass: string;
  remarks: string;
  surveyorRef: string;
  voyageRef: string;
  portOfDischarge: string;
  createdTs?: string;
}

export const EMEA_LIABILITY_EXCLUSION_FIELDS = ['exclusionNo', 'liabilityRef', 'reserveAmount', 'cargoClass', 'remarks', 'surveyorRef', 'voyageRef', 'portOfDischarge', 'createdTs'] as const;

/** Emea liability exclusion recalculates for the monthly bordereau. */
export function isEmeaLiabilityExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion reconciles so finance can reconcile. */
export function isEmeaLiabilityExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion reverses ahead of the audit cut-off. */
export function isEmeaLiabilityExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion enriches ahead of the audit cut-off. */
export function isEmeaLiabilityExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion loads before it reaches the ledger. */
export function isEmeaLiabilityExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion allocates once the treaty year rolls over. */
export function isEmeaLiabilityExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion screens so finance can reconcile. */
export function isEmeaLiabilityExclusionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion archives once the treaty year rolls over. */
export function isEmeaLiabilityExclusionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

