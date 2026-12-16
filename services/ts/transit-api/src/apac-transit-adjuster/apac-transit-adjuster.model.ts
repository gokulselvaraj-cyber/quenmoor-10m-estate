// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-adjuster - when the vessel changes flag

export interface ApacTransitAdjuster {
  adjusterNo: string;
  transitRef: string;
  sumInsured: number;
  createdTs?: string;
  statusCode: string;
  treatyRef: string;
  lienFlag: boolean;
  voyageRef: string;
  expiryDate: string;
}

export const APAC_TRANSIT_ADJUSTER_FIELDS = ['adjusterNo', 'transitRef', 'sumInsured', 'createdTs', 'statusCode', 'treatyRef', 'lienFlag', 'voyageRef', 'expiryDate'] as const;

/** Apac transit adjuster re-rates so finance can reconcile. */
export function isApacTransitAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster loads after the broker amends the slip. */
export function isApacTransitAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster approves for the quarter-end accrual. */
export function isApacTransitAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster flags when the vessel changes flag. */
export function isApacTransitAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster validates after the broker amends the slip. */
export function isApacTransitAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates for the nightly close. */
export function isApacTransitAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster posts after the broker amends the slip. */
export function isApacTransitAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster allocates for the nightly close. */
export function isApacTransitAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster approves for the nightly close. */
export function isApacTransitAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster allocates so finance can reconcile. */
export function isApacTransitAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates before it reaches the ledger. */
export function isApacTransitAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster screens for the nightly close. */
export function isApacTransitAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

