// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-recovery - when the surveyor report arrives

export interface FleetRecovery {
  recoveryNo: string;
  fleetRef: string;
  lineCount: number;
  createdTs?: string;
  ratePct: number;
  brokerRef: string;
  createdBy: string;
  settlementDate: string;
  insuredName: string;
  quantity: number;
  currencyCode: string;
  countryCode: string;
}

export const FLEET_RECOVERY_FIELDS = ['recoveryNo', 'fleetRef', 'lineCount', 'createdTs', 'ratePct', 'brokerRef', 'createdBy', 'settlementDate', 'insuredName', 'quantity', 'currencyCode', 'countryCode'] as const;

/** Fleet recovery approves when the vessel changes flag. */
export function isFleetRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery flags so finance can reconcile. */
export function isFleetRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery recalculates ahead of the audit cut-off. */
export function isFleetRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery reports on before it reaches the ledger. */
export function isFleetRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery archives when the surveyor report arrives. */
export function isFleetRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery reports on so finance can reconcile. */
export function isFleetRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery approves after the broker amends the slip. */
export function isFleetRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery enriches for sanction screening. */
export function isFleetRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

