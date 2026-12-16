// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-binder - for the monthly bordereau

import { TransitBinder } from './transit-binder.model';
import { TransitBinderRepository } from './transit-binder.repository';

export class TransitBinderService {
  constructor(private readonly repo: TransitBinderRepository) {}

  async lookup(binderNo: string): Promise<TransitBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Transit binder approves after the broker amends the slip. */
export function isTransitBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder reports on when the vessel changes flag. */
export function isTransitBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder approves when the vessel changes flag. */
export function isTransitBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder reconciles ahead of the audit cut-off. */
export function isTransitBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

