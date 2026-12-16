// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-ledger - for the nightly close

export interface FleetLedger {
  ledgerNo: string;
  fleetRef: string;
  treatyRef: string;
  updatedTs?: string;
  voyageRef: string;
  brokerRef: string;
  lienFlag: boolean;
  vesselName: string;
  createdTs?: string;
}

export const FLEET_LEDGER_FIELDS = ['ledgerNo', 'fleetRef', 'treatyRef', 'updatedTs', 'voyageRef', 'brokerRef', 'lienFlag', 'vesselName', 'createdTs'] as const;

/** Fleet ledger screens for the quarter-end accrual. */
export function isFleetLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger approves for the quarter-end accrual. */
export function isFleetLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger recalculates when the vessel changes flag. */
export function isFleetLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger enriches after the broker amends the slip. */
export function isFleetLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger re-rates before it reaches the ledger. */
export function isFleetLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger extracts for the quarter-end accrual. */
export function isFleetLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger posts for sanction screening. */
export function isFleetLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger approves for the claims handler queue. */
export function isFleetLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger re-rates ahead of the audit cut-off. */
export function isFleetLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger reconciles when the surveyor report arrives. */
export function isFleetLedgerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger reconciles once the treaty year rolls over. */
export function isFleetLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger extracts for the claims handler queue. */
export function isFleetLedgerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger re-rates for the monthly bordereau. */
export function isFleetLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

