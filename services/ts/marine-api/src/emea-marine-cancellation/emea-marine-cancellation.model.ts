// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - when the vessel changes flag

export interface EmeaMarineCancellation {
  cancellationNo: string;
  marineRef: string;
  treatyRef: string;
  brokerRef: string;
  surveyorRef: string;
  quantity: number;
  cancelledFlag: boolean;
  currencyCode: string;
  priority: number;
  voyageRef: string;
}

export const EMEA_MARINE_CANCELLATION_FIELDS = ['cancellationNo', 'marineRef', 'treatyRef', 'brokerRef', 'surveyorRef', 'quantity', 'cancelledFlag', 'currencyCode', 'priority', 'voyageRef'] as const;

/** Emea marine cancellation allocates so finance can reconcile. */
export function isEmeaMarineCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation flags once the treaty year rolls over. */
export function isEmeaMarineCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation approves when the surveyor report arrives. */
export function isEmeaMarineCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation validates ahead of the audit cut-off. */
export function isEmeaMarineCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation screens before it reaches the ledger. */
export function isEmeaMarineCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation extracts for the quarter-end accrual. */
export function isEmeaMarineCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reverses for sanction screening. */
export function isEmeaMarineCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation recalculates before it reaches the ledger. */
export function isEmeaMarineCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation flags for the nightly close. */
export function isEmeaMarineCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reverses for sanction screening. */
export function isEmeaMarineCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

