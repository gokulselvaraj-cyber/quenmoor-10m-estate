// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-binder - for the nightly close

import { EmeaLiabilityBinder } from './emea-liability-binder.model';
import { EmeaLiabilityBinderRepository } from './emea-liability-binder.repository';

export class EmeaLiabilityBinderService {
  constructor(private readonly repo: EmeaLiabilityBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaLiabilityBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea liability binder approves before it reaches the ledger. */
export function isEmeaLiabilityBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder recalculates for the monthly bordereau. */
export function isEmeaLiabilityBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder re-rates after the broker amends the slip. */
export function isEmeaLiabilityBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder reconciles for the monthly bordereau. */
export function isEmeaLiabilityBinderWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability binder flags when the vessel changes flag. */
export function isEmeaLiabilityBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder approves ahead of the audit cut-off. */
export function isEmeaLiabilityBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

