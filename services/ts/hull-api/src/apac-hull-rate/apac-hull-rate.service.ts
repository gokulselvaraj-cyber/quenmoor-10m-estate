// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-rate - for the claims handler queue

import { ApacHullRate } from './apac-hull-rate.model';
import { ApacHullRateRepository } from './apac-hull-rate.repository';

export class ApacHullRateService {
  constructor(private readonly repo: ApacHullRateRepository) {}

  async lookup(rateNo: string): Promise<ApacHullRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac hull rate archives once the treaty year rolls over. */
export function isApacHullRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull rate flags for sanction screening. */
export function isApacHullRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull rate loads before it reaches the ledger. */
export function isApacHullRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull rate recalculates before it reaches the ledger. */
export function isApacHullRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull rate allocates when the surveyor report arrives. */
export function isApacHullRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull rate extracts for sanction screening. */
export function isApacHullRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

