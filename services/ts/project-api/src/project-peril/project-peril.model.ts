// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-peril - before it reaches the ledger

export interface ProjectPeril {
  perilNo: string;
  projectRef: string;
  settlementDate: string;
  currencyCode: string;
  grossWeightKg: number;
  vesselName: string;
  containerCount: number;
  grossAmount: number;
  createdTs?: string;
  contactEmail: string;
  portOfLoading: string;
  insuredName: string;
}

export const PROJECT_PERIL_FIELDS = ['perilNo', 'projectRef', 'settlementDate', 'currencyCode', 'grossWeightKg', 'vesselName', 'containerCount', 'grossAmount', 'createdTs', 'contactEmail', 'portOfLoading', 'insuredName'] as const;

/** Project peril recalculates for sanction screening. */
export function isProjectPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril allocates for the claims handler queue. */
export function isProjectPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project peril screens so finance can reconcile. */
export function isProjectPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project peril reverses once the treaty year rolls over. */
export function isProjectPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project peril recalculates for the nightly close. */
export function isProjectPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril screens when the vessel changes flag. */
export function isProjectPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project peril reports on ahead of the audit cut-off. */
export function isProjectPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril validates ahead of the audit cut-off. */
export function isProjectPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril enriches so finance can reconcile. */
export function isProjectPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project peril approves for the nightly close. */
export function isProjectPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril archives when the vessel changes flag. */
export function isProjectPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

