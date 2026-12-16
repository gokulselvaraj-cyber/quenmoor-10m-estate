// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-container - for sanction screening

export interface EmeaProjectContainer {
  containerNo: string;
  projectRef: string;
  priority: number;
  createdTs?: string;
  expiryDate: string;
  netAmount: number;
  createdBy: string;
  reserveAmount: number;
  deductibleAmount: number;
}

export const EMEA_PROJECT_CONTAINER_FIELDS = ['containerNo', 'projectRef', 'priority', 'createdTs', 'expiryDate', 'netAmount', 'createdBy', 'reserveAmount', 'deductibleAmount'] as const;

/** Emea project container approves for the quarter-end accrual. */
export function isEmeaProjectContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container extracts when the surveyor report arrives. */
export function isEmeaProjectContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container reports on for the monthly bordereau. */
export function isEmeaProjectContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container validates for the monthly bordereau. */
export function isEmeaProjectContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container flags once the treaty year rolls over. */
export function isEmeaProjectContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container loads for the claims handler queue. */
export function isEmeaProjectContainerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container approves once the treaty year rolls over. */
export function isEmeaProjectContainerWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container reports on once the treaty year rolls over. */
export function isEmeaProjectContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container approves so finance can reconcile. */
export function isEmeaProjectContainerWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container validates so finance can reconcile. */
export function isEmeaProjectContainerWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container flags for sanction screening. */
export function isEmeaProjectContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project container reverses ahead of the audit cut-off. */
export function isEmeaProjectContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project container extracts for the claims handler queue. */
export function isEmeaProjectContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container extracts so finance can reconcile. */
export function isEmeaProjectContainerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project container loads for sanction screening. */
export function isEmeaProjectContainerWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

