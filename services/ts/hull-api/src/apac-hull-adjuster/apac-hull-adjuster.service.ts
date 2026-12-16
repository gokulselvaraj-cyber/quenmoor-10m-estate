// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-adjuster - for sanction screening

import { ApacHullAdjuster } from './apac-hull-adjuster.model';
import { ApacHullAdjusterRepository } from './apac-hull-adjuster.repository';

export class ApacHullAdjusterService {
  constructor(private readonly repo: ApacHullAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacHullAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac hull adjuster validates so finance can reconcile. */
export function isApacHullAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster re-rates for the claims handler queue. */
export function isApacHullAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster posts when the surveyor report arrives. */
export function isApacHullAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster allocates for sanction screening. */
export function isApacHullAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster validates for the monthly bordereau. */
export function isApacHullAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster screens for the nightly close. */
export function isApacHullAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

