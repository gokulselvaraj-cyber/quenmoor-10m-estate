// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reconciliation - ahead of the audit cut-off

import { EmeaFleetReconciliation } from './emea-fleet-reconciliation.model';
import { EmeaFleetReconciliationRepository } from './emea-fleet-reconciliation.repository';

export class EmeaFleetReconciliationService {
  constructor(private readonly repo: EmeaFleetReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaFleetReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea fleet reconciliation approves for sanction screening. */
export function isEmeaFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation approves for the monthly bordereau. */
export function isEmeaFleetReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation loads ahead of the audit cut-off. */
export function isEmeaFleetReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation loads before it reaches the ledger. */
export function isEmeaFleetReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation re-rates for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation enriches for the claims handler queue. */
export function isEmeaFleetReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

