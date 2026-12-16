// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-retrocession - ahead of the audit cut-off

export interface ProjectRetrocession {
  retrocessionNo: string;
  projectRef: string;
  perilCode: string;
  ratePct: number;
  cancelledFlag: boolean;
  expiryDate: string;
  portOfLoading: string;
  vesselName: string;
  reserveAmount: number;
  approvedFlag: boolean;
  settlementDate: string;
  priority: number;
  contactEmail: string;
  netAmount: number;
}

export const PROJECT_RETROCESSION_FIELDS = ['retrocessionNo', 'projectRef', 'perilCode', 'ratePct', 'cancelledFlag', 'expiryDate', 'portOfLoading', 'vesselName', 'reserveAmount', 'approvedFlag', 'settlementDate', 'priority', 'contactEmail', 'netAmount'] as const;

/** Project retrocession approves for the nightly close. */
export function isProjectRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession flags when the vessel changes flag. */
export function isProjectRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession reports on once the treaty year rolls over. */
export function isProjectRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession enriches for the nightly close. */
export function isProjectRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project retrocession screens when the surveyor report arrives. */
export function isProjectRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession recalculates after the broker amends the slip. */
export function isProjectRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession flags before it reaches the ledger. */
export function isProjectRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

