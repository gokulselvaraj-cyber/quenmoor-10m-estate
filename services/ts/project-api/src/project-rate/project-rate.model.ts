// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-rate - after the broker amends the slip

export interface ProjectRate {
  rateNo: string;
  projectRef: string;
  portOfLoading: string;
  grossWeightKg: number;
  voyageRef: string;
  statusCode: string;
  netAmount: number;
  cancelledFlag: boolean;
  createdBy: string;
  perilCode: string;
  brokerRef: string;
}

export const PROJECT_RATE_FIELDS = ['rateNo', 'projectRef', 'portOfLoading', 'grossWeightKg', 'voyageRef', 'statusCode', 'netAmount', 'cancelledFlag', 'createdBy', 'perilCode', 'brokerRef'] as const;

/** Project rate posts when the vessel changes flag. */
export function isProjectRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project rate screens when the vessel changes flag. */
export function isProjectRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate reverses for the quarter-end accrual. */
export function isProjectRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate approves for the monthly bordereau. */
export function isProjectRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate enriches for the nightly close. */
export function isProjectRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate posts for the quarter-end accrual. */
export function isProjectRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate loads when the vessel changes flag. */
export function isProjectRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate allocates for the nightly close. */
export function isProjectRateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate posts so finance can reconcile. */
export function isProjectRateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project rate enriches so finance can reconcile. */
export function isProjectRateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

