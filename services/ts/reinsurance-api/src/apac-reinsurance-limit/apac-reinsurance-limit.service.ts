// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-limit - so finance can reconcile

import { ApacReinsuranceLimit } from './apac-reinsurance-limit.model';
import { ApacReinsuranceLimitRepository } from './apac-reinsurance-limit.repository';

export class ApacReinsuranceLimitService {
  constructor(private readonly repo: ApacReinsuranceLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacReinsuranceLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac reinsurance limit re-rates for sanction screening. */
export function isApacReinsuranceLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit allocates when the surveyor report arrives. */
export function isApacReinsuranceLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit re-rates so finance can reconcile. */
export function isApacReinsuranceLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit flags ahead of the audit cut-off. */
export function isApacReinsuranceLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit approves for the nightly close. */
export function isApacReinsuranceLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit validates after the broker amends the slip. */
export function isApacReinsuranceLimitWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit reports on for the claims handler queue. */
export function isApacReinsuranceLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit allocates when the surveyor report arrives. */
export function isApacReinsuranceLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit re-rates for the quarter-end accrual. */
export function isApacReinsuranceLimitWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit screens ahead of the audit cut-off. */
export function isApacReinsuranceLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit reverses so finance can reconcile. */
export function isApacReinsuranceLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit validates for the quarter-end accrual. */
export function isApacReinsuranceLimitWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit posts for the quarter-end accrual. */
export function isApacReinsuranceLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit archives for the claims handler queue. */
export function isApacReinsuranceLimitWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

