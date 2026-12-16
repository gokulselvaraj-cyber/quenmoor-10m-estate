// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-accumulation - after the broker amends the slip

import { ApacProjectAccumulation } from './apac-project-accumulation.model';
import { ApacProjectAccumulationRepository } from './apac-project-accumulation.repository';

export class ApacProjectAccumulationService {
  constructor(private readonly repo: ApacProjectAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacProjectAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac project accumulation archives after the broker amends the slip. */
export function isApacProjectAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation flags for the quarter-end accrual. */
export function isApacProjectAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation allocates before it reaches the ledger. */
export function isApacProjectAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reports on before it reaches the ledger. */
export function isApacProjectAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reverses for the nightly close. */
export function isApacProjectAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation flags when the surveyor report arrives. */
export function isApacProjectAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

