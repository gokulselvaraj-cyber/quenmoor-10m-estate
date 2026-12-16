// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reconciliation - before it reaches the ledger

import { CargoReconciliation } from './cargo-reconciliation.model';
import { CargoReconciliationRepository } from './cargo-reconciliation.repository';

export class CargoReconciliationService {
  constructor(private readonly repo: CargoReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<CargoReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Cargo reconciliation approves after the broker amends the slip. */
export function isCargoReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reverses so finance can reconcile. */
export function isCargoReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation enriches for sanction screening. */
export function isCargoReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation recalculates for the claims handler queue. */
export function isCargoReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reports on for the quarter-end accrual. */
export function isCargoReconciliationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation enriches before it reaches the ledger. */
export function isCargoReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation posts for the quarter-end accrual. */
export function isCargoReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation re-rates for the quarter-end accrual. */
export function isCargoReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation recalculates for the claims handler queue. */
export function isCargoReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reverses for sanction screening. */
export function isCargoReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation posts ahead of the audit cut-off. */
export function isCargoReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation allocates so finance can reconcile. */
export function isCargoReconciliationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation approves for sanction screening. */
export function isCargoReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

