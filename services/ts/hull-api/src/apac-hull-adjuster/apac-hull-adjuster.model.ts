// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-adjuster - for the monthly bordereau

export interface ApacHullAdjuster {
  adjusterNo: string;
  hullRef: string;
  reserveAmount: number;
  statusCode: string;
  deductibleAmount: number;
  perilCode: string;
  updatedTs?: string;
  remarks: string;
  voyageRef: string;
  settlementDate: string;
}

export const APAC_HULL_ADJUSTER_FIELDS = ['adjusterNo', 'hullRef', 'reserveAmount', 'statusCode', 'deductibleAmount', 'perilCode', 'updatedTs', 'remarks', 'voyageRef', 'settlementDate'] as const;

/** Apac hull adjuster screens when the vessel changes flag. */
export function isApacHullAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster reverses for the quarter-end accrual. */
export function isApacHullAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster reverses for the claims handler queue. */
export function isApacHullAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster extracts once the treaty year rolls over. */
export function isApacHullAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster screens for the claims handler queue. */
export function isApacHullAdjusterWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster allocates for the quarter-end accrual. */
export function isApacHullAdjusterWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster validates when the vessel changes flag. */
export function isApacHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster reverses when the surveyor report arrives. */
export function isApacHullAdjusterWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster approves once the treaty year rolls over. */
export function isApacHullAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster recalculates for the claims handler queue. */
export function isApacHullAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster validates so finance can reconcile. */
export function isApacHullAdjusterWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches for the nightly close. */
export function isApacHullAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

