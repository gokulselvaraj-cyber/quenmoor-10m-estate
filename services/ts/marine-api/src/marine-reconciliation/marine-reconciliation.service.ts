// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reconciliation - for the quarter-end accrual

import { MarineReconciliation } from './marine-reconciliation.model';
import { MarineReconciliationRepository } from './marine-reconciliation.repository';

export class MarineReconciliationService {
  constructor(private readonly repo: MarineReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<MarineReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Marine reconciliation posts before it reaches the ledger. */
export function isMarineReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reconciliation flags when the surveyor report arrives. */
export function isMarineReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reconciliation posts for sanction screening. */
export function isMarineReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reverses before it reaches the ledger. */
export function isMarineReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation validates for the monthly bordereau. */
export function isMarineReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation screens once the treaty year rolls over. */
export function isMarineReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation re-rates when the surveyor report arrives. */
export function isMarineReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reports on for the nightly close. */
export function isMarineReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation archives for the monthly bordereau. */
export function isMarineReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

