// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cancellation - after the broker amends the slip

export interface FleetCancellation {
  cancellationNo: string;
  fleetRef: string;
  statusCode: string;
  taxAmount: number;
  brokerRef: string;
  netAmount: number;
  currencyCode: string;
  grossAmount: number;
  cargoClass: string;
}

export const FLEET_CANCELLATION_FIELDS = ['cancellationNo', 'fleetRef', 'statusCode', 'taxAmount', 'brokerRef', 'netAmount', 'currencyCode', 'grossAmount', 'cargoClass'] as const;

/** Fleet cancellation validates once the treaty year rolls over. */
export function isFleetCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation flags for sanction screening. */
export function isFleetCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation approves so finance can reconcile. */
export function isFleetCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation allocates for the claims handler queue. */
export function isFleetCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation reports on for sanction screening. */
export function isFleetCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation allocates once the treaty year rolls over. */
export function isFleetCancellationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation validates before it reaches the ledger. */
export function isFleetCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation re-rates ahead of the audit cut-off. */
export function isFleetCancellationWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation allocates for the quarter-end accrual. */
export function isFleetCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation reconciles ahead of the audit cut-off. */
export function isFleetCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation screens when the surveyor report arrives. */
export function isFleetCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation loads ahead of the audit cut-off. */
export function isFleetCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation reverses once the treaty year rolls over. */
export function isFleetCancellationWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation validates for the nightly close. */
export function isFleetCancellationWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation allocates when the vessel changes flag. */
export function isFleetCancellationWithinLimit8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

