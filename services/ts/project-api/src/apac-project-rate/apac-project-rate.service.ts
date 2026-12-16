// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-rate - after the broker amends the slip

import { ApacProjectRate } from './apac-project-rate.model';
import { ApacProjectRateRepository } from './apac-project-rate.repository';

export class ApacProjectRateService {
  constructor(private readonly repo: ApacProjectRateRepository) {}

  async lookup(rateNo: string): Promise<ApacProjectRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac project rate approves before it reaches the ledger. */
export function isApacProjectRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate allocates for the monthly bordereau. */
export function isApacProjectRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project rate allocates for sanction screening. */
export function isApacProjectRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project rate validates once the treaty year rolls over. */
export function isApacProjectRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

