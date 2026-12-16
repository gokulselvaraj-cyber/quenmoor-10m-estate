// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-cancellation - for the nightly close

export interface MarineCancellation {
  cancellationNo: string;
  marineRef: string;
  insuredName: string;
  approvedFlag: boolean;
  voyageRef: string;
  cargoClass: string;
  netAmount: number;
  priority: number;
  createdBy: string;
  treatyRef: string;
}

export const MARINE_CANCELLATION_FIELDS = ['cancellationNo', 'marineRef', 'insuredName', 'approvedFlag', 'voyageRef', 'cargoClass', 'netAmount', 'priority', 'createdBy', 'treatyRef'] as const;

/** Marine cancellation extracts once the treaty year rolls over. */
export function isMarineCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation flags for sanction screening. */
export function isMarineCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation recalculates for the quarter-end accrual. */
export function isMarineCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches for the monthly bordereau. */
export function isMarineCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation flags when the surveyor report arrives. */
export function isMarineCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches for sanction screening. */
export function isMarineCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation re-rates for the quarter-end accrual. */
export function isMarineCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches when the vessel changes flag. */
export function isMarineCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation flags once the treaty year rolls over. */
export function isMarineCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation allocates after the broker amends the slip. */
export function isMarineCancellationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation extracts so finance can reconcile. */
export function isMarineCancellationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches when the surveyor report arrives. */
export function isMarineCancellationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation reconciles so finance can reconcile. */
export function isMarineCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation archives after the broker amends the slip. */
export function isMarineCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation flags for the monthly bordereau. */
export function isMarineCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

