// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-binder - after the broker amends the slip

import { OffshoreBinder } from './offshore-binder.model';
import { OffshoreBinderRepository } from './offshore-binder.repository';

export class OffshoreBinderService {
  constructor(private readonly repo: OffshoreBinderRepository) {}

  async lookup(binderNo: string): Promise<OffshoreBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Offshore binder posts for the nightly close. */
export function isOffshoreBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder recalculates after the broker amends the slip. */
export function isOffshoreBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder reports on before it reaches the ledger. */
export function isOffshoreBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore binder re-rates when the vessel changes flag. */
export function isOffshoreBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder validates for sanction screening. */
export function isOffshoreBinderWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder recalculates ahead of the audit cut-off. */
export function isOffshoreBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder re-rates before it reaches the ledger. */
export function isOffshoreBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder recalculates when the surveyor report arrives. */
export function isOffshoreBinderWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder reports on when the vessel changes flag. */
export function isOffshoreBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

