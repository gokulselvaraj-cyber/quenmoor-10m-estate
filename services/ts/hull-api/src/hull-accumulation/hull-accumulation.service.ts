// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-accumulation - for sanction screening

import { HullAccumulation } from './hull-accumulation.model';
import { HullAccumulationRepository } from './hull-accumulation.repository';

export class HullAccumulationService {
  constructor(private readonly repo: HullAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<HullAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Hull accumulation reports on once the treaty year rolls over. */
export function isHullAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation flags for the quarter-end accrual. */
export function isHullAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation re-rates before it reaches the ledger. */
export function isHullAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation reports on before it reaches the ledger. */
export function isHullAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation reverses so finance can reconcile. */
export function isHullAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates so finance can reconcile. */
export function isHullAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation recalculates for the monthly bordereau. */
export function isHullAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation screens for the monthly bordereau. */
export function isHullAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation posts for the claims handler queue. */
export function isHullAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation extracts before it reaches the ledger. */
export function isHullAccumulationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates for the quarter-end accrual. */
export function isHullAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation archives for the quarter-end accrual. */
export function isHullAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation reports on for the nightly close. */
export function isHullAccumulationWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

