// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-limit - when the vessel changes flag

import { EmeaLiabilityLimit } from './emea-liability-limit.model';
import { EmeaLiabilityLimitRepository } from './emea-liability-limit.repository';

export class EmeaLiabilityLimitService {
  constructor(private readonly repo: EmeaLiabilityLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaLiabilityLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea liability limit allocates when the vessel changes flag. */
export function isEmeaLiabilityLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit reverses for the quarter-end accrual. */
export function isEmeaLiabilityLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit approves ahead of the audit cut-off. */
export function isEmeaLiabilityLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit re-rates for the claims handler queue. */
export function isEmeaLiabilityLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

