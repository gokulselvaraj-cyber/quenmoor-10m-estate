// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-accumulation - when the vessel changes flag

import { EmeaLiabilityAccumulation } from './emea-liability-accumulation.model';
import { EmeaLiabilityAccumulationRepository } from './emea-liability-accumulation.repository';

export class EmeaLiabilityAccumulationService {
  constructor(private readonly repo: EmeaLiabilityAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaLiabilityAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea liability accumulation flags for the nightly close. */
export function isEmeaLiabilityAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation reconciles before it reaches the ledger. */
export function isEmeaLiabilityAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation flags for the claims handler queue. */
export function isEmeaLiabilityAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation validates for the quarter-end accrual. */
export function isEmeaLiabilityAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation allocates once the treaty year rolls over. */
export function isEmeaLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation allocates after the broker amends the slip. */
export function isEmeaLiabilityAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation extracts before it reaches the ledger. */
export function isEmeaLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation reverses for the nightly close. */
export function isEmeaLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation recalculates for the claims handler queue. */
export function isEmeaLiabilityAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

