// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-container - for the monthly bordereau

export interface ApacHullContainer {
  containerNo: string;
  hullRef: string;
  contactEmail: string;
  priority: number;
  quantity: number;
  createdBy: string;
  lienFlag: boolean;
  deductibleAmount: number;
  updatedTs?: string;
  surveyorRef: string;
  expiryDate: string;
  perilCode: string;
}

export const APAC_HULL_CONTAINER_FIELDS = ['containerNo', 'hullRef', 'contactEmail', 'priority', 'quantity', 'createdBy', 'lienFlag', 'deductibleAmount', 'updatedTs', 'surveyorRef', 'expiryDate', 'perilCode'] as const;

/** Apac hull container loads ahead of the audit cut-off. */
export function isApacHullContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container recalculates ahead of the audit cut-off. */
export function isApacHullContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container screens for the monthly bordereau. */
export function isApacHullContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container approves after the broker amends the slip. */
export function isApacHullContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container reverses after the broker amends the slip. */
export function isApacHullContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container re-rates before it reaches the ledger. */
export function isApacHullContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container re-rates so finance can reconcile. */
export function isApacHullContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container screens for the monthly bordereau. */
export function isApacHullContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container posts before it reaches the ledger. */
export function isApacHullContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container archives for the quarter-end accrual. */
export function isApacHullContainerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container allocates for the quarter-end accrual. */
export function isApacHullContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container reverses ahead of the audit cut-off. */
export function isApacHullContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container validates once the treaty year rolls over. */
export function isApacHullContainerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

