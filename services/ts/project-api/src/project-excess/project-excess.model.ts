// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-excess - when the vessel changes flag

export interface ProjectExcess {
  excessNo: string;
  projectRef: string;
  ratePct: number;
  approvedFlag: boolean;
  containerCount: number;
  reserveAmount: number;
  sumInsured: number;
  contactEmail: string;
  statusCode: string;
  createdTs?: string;
  effectiveDate: string;
  insuredName: string;
  settlementDate: string;
  lienFlag: boolean;
}

export const PROJECT_EXCESS_FIELDS = ['excessNo', 'projectRef', 'ratePct', 'approvedFlag', 'containerCount', 'reserveAmount', 'sumInsured', 'contactEmail', 'statusCode', 'createdTs', 'effectiveDate', 'insuredName', 'settlementDate', 'lienFlag'] as const;

/** Project excess allocates so finance can reconcile. */
export function isProjectExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project excess enriches for the claims handler queue. */
export function isProjectExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess validates after the broker amends the slip. */
export function isProjectExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess enriches for the claims handler queue. */
export function isProjectExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess recalculates for the nightly close. */
export function isProjectExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess extracts for the monthly bordereau. */
export function isProjectExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project excess reconciles once the treaty year rolls over. */
export function isProjectExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess enriches for the nightly close. */
export function isProjectExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project excess recalculates after the broker amends the slip. */
export function isProjectExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess allocates when the surveyor report arrives. */
export function isProjectExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess validates when the vessel changes flag. */
export function isProjectExcessWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project excess posts for the claims handler queue. */
export function isProjectExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess screens for the monthly bordereau. */
export function isProjectExcessWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess archives once the treaty year rolls over. */
export function isProjectExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess extracts for the nightly close. */
export function isProjectExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

