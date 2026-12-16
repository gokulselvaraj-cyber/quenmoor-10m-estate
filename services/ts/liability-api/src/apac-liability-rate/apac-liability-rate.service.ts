// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-rate - ahead of the audit cut-off

import { ApacLiabilityRate } from './apac-liability-rate.model';
import { ApacLiabilityRateRepository } from './apac-liability-rate.repository';

export class ApacLiabilityRateService {
  constructor(private readonly repo: ApacLiabilityRateRepository) {}

  async lookup(rateNo: string): Promise<ApacLiabilityRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac liability rate extracts for the nightly close. */
export function isApacLiabilityRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate approves for the nightly close. */
export function isApacLiabilityRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate reports on so finance can reconcile. */
export function isApacLiabilityRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate enriches ahead of the audit cut-off. */
export function isApacLiabilityRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate posts for the nightly close. */
export function isApacLiabilityRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate re-rates when the surveyor report arrives. */
export function isApacLiabilityRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate extracts after the broker amends the slip. */
export function isApacLiabilityRateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate re-rates ahead of the audit cut-off. */
export function isApacLiabilityRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate flags after the broker amends the slip. */
export function isApacLiabilityRateWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

