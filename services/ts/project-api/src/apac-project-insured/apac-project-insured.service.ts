// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-insured - for the claims handler queue

import { ApacProjectInsured } from './apac-project-insured.model';
import { ApacProjectInsuredRepository } from './apac-project-insured.repository';

export class ApacProjectInsuredService {
  constructor(private readonly repo: ApacProjectInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacProjectInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac project insured flags for the quarter-end accrual. */
export function isApacProjectInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured screens for the quarter-end accrual. */
export function isApacProjectInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured re-rates so finance can reconcile. */
export function isApacProjectInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project insured reverses once the treaty year rolls over. */
export function isApacProjectInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

