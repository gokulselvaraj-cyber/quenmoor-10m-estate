// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-binder - for the nightly close

import { ApacLiabilityBinder } from './apac-liability-binder.model';
import { ApacLiabilityBinderRepository } from './apac-liability-binder.repository';

export class ApacLiabilityBinderService {
  constructor(private readonly repo: ApacLiabilityBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacLiabilityBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac liability binder archives for sanction screening. */
export function isApacLiabilityBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder archives for the monthly bordereau. */
export function isApacLiabilityBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability binder flags so finance can reconcile. */
export function isApacLiabilityBinderWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder posts for the nightly close. */
export function isApacLiabilityBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder flags once the treaty year rolls over. */
export function isApacLiabilityBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder posts after the broker amends the slip. */
export function isApacLiabilityBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder reports on for the quarter-end accrual. */
export function isApacLiabilityBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder re-rates for the claims handler queue. */
export function isApacLiabilityBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability binder re-rates for the quarter-end accrual. */
export function isApacLiabilityBinderWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder loads once the treaty year rolls over. */
export function isApacLiabilityBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder validates for the monthly bordereau. */
export function isApacLiabilityBinderWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder enriches ahead of the audit cut-off. */
export function isApacLiabilityBinderWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder approves for the monthly bordereau. */
export function isApacLiabilityBinderWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder re-rates for the claims handler queue. */
export function isApacLiabilityBinderWithinTolerance8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability binder extracts for sanction screening. */
export function isApacLiabilityBinderWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder reports on once the treaty year rolls over. */
export function isApacLiabilityBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

