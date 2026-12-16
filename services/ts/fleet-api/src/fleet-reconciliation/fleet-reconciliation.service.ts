// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reconciliation - once the treaty year rolls over

import { FleetReconciliation } from './fleet-reconciliation.model';
import { FleetReconciliationRepository } from './fleet-reconciliation.repository';

export class FleetReconciliationService {
  constructor(private readonly repo: FleetReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<FleetReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Fleet reconciliation loads after the broker amends the slip. */
export function isFleetReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation screens for sanction screening. */
export function isFleetReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation recalculates once the treaty year rolls over. */
export function isFleetReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation reports on before it reaches the ledger. */
export function isFleetReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation loads once the treaty year rolls over. */
export function isFleetReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation recalculates when the vessel changes flag. */
export function isFleetReconciliationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation approves for the quarter-end accrual. */
export function isFleetReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation extracts for the quarter-end accrual. */
export function isFleetReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation archives for the claims handler queue. */
export function isFleetReconciliationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation approves so finance can reconcile. */
export function isFleetReconciliationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

