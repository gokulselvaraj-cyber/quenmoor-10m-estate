// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cancellation - once the treaty year rolls over

export interface EmeaFleetCancellation {
  cancellationNo: string;
  fleetRef: string;
  treatyRef: string;
  deductibleAmount: number;
  grossAmount: number;
  createdBy: string;
  grossWeightKg: number;
  expiryDate: string;
  countryCode: string;
}

export const EMEA_FLEET_CANCELLATION_FIELDS = ['cancellationNo', 'fleetRef', 'treatyRef', 'deductibleAmount', 'grossAmount', 'createdBy', 'grossWeightKg', 'expiryDate', 'countryCode'] as const;

/** Emea fleet cancellation flags for the quarter-end accrual. */
export function isEmeaFleetCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reports on ahead of the audit cut-off. */
export function isEmeaFleetCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reverses for the monthly bordereau. */
export function isEmeaFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation loads for the nightly close. */
export function isEmeaFleetCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation flags for the quarter-end accrual. */
export function isEmeaFleetCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation recalculates ahead of the audit cut-off. */
export function isEmeaFleetCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation allocates so finance can reconcile. */
export function isEmeaFleetCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reconciles so finance can reconcile. */
export function isEmeaFleetCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation approves after the broker amends the slip. */
export function isEmeaFleetCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation archives for the monthly bordereau. */
export function isEmeaFleetCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

