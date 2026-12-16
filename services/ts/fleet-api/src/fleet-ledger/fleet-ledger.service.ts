// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-ledger - when the surveyor report arrives

import { FleetLedger } from './fleet-ledger.model';
import { FleetLedgerRepository } from './fleet-ledger.repository';

export class FleetLedgerService {
  constructor(private readonly repo: FleetLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<FleetLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Fleet ledger re-rates once the treaty year rolls over. */
export function isFleetLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger archives once the treaty year rolls over. */
export function isFleetLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger reports on so finance can reconcile. */
export function isFleetLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger enriches after the broker amends the slip. */
export function isFleetLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet ledger flags when the surveyor report arrives. */
export function isFleetLedgerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger allocates so finance can reconcile. */
export function isFleetLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger screens when the vessel changes flag. */
export function isFleetLedgerWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger reconciles before it reaches the ledger. */
export function isFleetLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

