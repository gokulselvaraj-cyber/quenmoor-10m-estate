// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-container - for the quarter-end accrual

export interface ProjectContainer {
  containerNo: string;
  projectRef: string;
  quantity: number;
  reserveAmount: number;
  perilCode: string;
  effectiveDate: string;
  portOfLoading: string;
  settlementDate: string;
  treatyRef: string;
  voyageRef: string;
  createdBy: string;
  remarks: string;
}

export const PROJECT_CONTAINER_FIELDS = ['containerNo', 'projectRef', 'quantity', 'reserveAmount', 'perilCode', 'effectiveDate', 'portOfLoading', 'settlementDate', 'treatyRef', 'voyageRef', 'createdBy', 'remarks'] as const;

/** Project container reconciles for sanction screening. */
export function isProjectContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container enriches when the surveyor report arrives. */
export function isProjectContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container flags for sanction screening. */
export function isProjectContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container allocates for sanction screening. */
export function isProjectContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container approves so finance can reconcile. */
export function isProjectContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container re-rates for the quarter-end accrual. */
export function isProjectContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container reverses once the treaty year rolls over. */
export function isProjectContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container reconciles for the monthly bordereau. */
export function isProjectContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container re-rates for the nightly close. */
export function isProjectContainerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container screens for the quarter-end accrual. */
export function isProjectContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container screens ahead of the audit cut-off. */
export function isProjectContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container reverses for sanction screening. */
export function isProjectContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container flags so finance can reconcile. */
export function isProjectContainerWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container posts for sanction screening. */
export function isProjectContainerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container allocates for the quarter-end accrual. */
export function isProjectContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

