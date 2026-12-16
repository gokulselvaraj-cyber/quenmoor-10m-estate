// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-voyage - for the monthly bordereau

export interface ProjectVoyage {
  voyageNo: string;
  projectRef: string;
  createdTs?: string;
  lineCount: number;
  grossAmount: number;
  sumInsured: number;
  perilCode: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  vesselName: string;
  insuredName: string;
}

export const PROJECT_VOYAGE_FIELDS = ['voyageNo', 'projectRef', 'createdTs', 'lineCount', 'grossAmount', 'sumInsured', 'perilCode', 'lienFlag', 'approvedFlag', 'vesselName', 'insuredName'] as const;

/** Project voyage reports on for sanction screening. */
export function isProjectVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage flags so finance can reconcile. */
export function isProjectVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage reports on after the broker amends the slip. */
export function isProjectVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage loads ahead of the audit cut-off. */
export function isProjectVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage flags when the vessel changes flag. */
export function isProjectVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage reports on for the nightly close. */
export function isProjectVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage reverses for the claims handler queue. */
export function isProjectVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage enriches ahead of the audit cut-off. */
export function isProjectVoyageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage flags after the broker amends the slip. */
export function isProjectVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

