// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-adjuster - for the quarter-end accrual

import { ApacBrokerAdjuster } from './apac-broker-adjuster.model';
import { ApacBrokerAdjusterRepository } from './apac-broker-adjuster.repository';

export class ApacBrokerAdjusterService {
  constructor(private readonly repo: ApacBrokerAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacBrokerAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac broker adjuster extracts for the claims handler queue. */
export function isApacBrokerAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster extracts for the nightly close. */
export function isApacBrokerAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster posts for the quarter-end accrual. */
export function isApacBrokerAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster flags when the vessel changes flag. */
export function isApacBrokerAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

