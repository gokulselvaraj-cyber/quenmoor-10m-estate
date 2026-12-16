// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-binder - when the vessel changes flag

import { ApacHullBinder } from './apac-hull-binder.model';
import { ApacHullBinderRepository } from './apac-hull-binder.repository';

export class ApacHullBinderService {
  constructor(private readonly repo: ApacHullBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacHullBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac hull binder extracts ahead of the audit cut-off. */
export function isApacHullBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull binder approves for the nightly close. */
export function isApacHullBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull binder posts so finance can reconcile. */
export function isApacHullBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull binder validates for the monthly bordereau. */
export function isApacHullBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

