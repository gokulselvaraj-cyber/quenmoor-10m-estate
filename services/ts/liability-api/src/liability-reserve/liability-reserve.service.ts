// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - when the vessel changes flag

import { LiabilityReserve } from './liability-reserve.model';
import { LiabilityReserveRepository } from './liability-reserve.repository';

export class LiabilityReserveService {
  constructor(private readonly repo: LiabilityReserveRepository) {}

  async lookup(reserveNo: string): Promise<LiabilityReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Liability reserve reconciles for sanction screening. */
export function isLiabilityReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve recalculates for the monthly bordereau. */
export function isLiabilityReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve enriches for the nightly close. */
export function isLiabilityReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve archives for the claims handler queue. */
export function isLiabilityReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve approves when the vessel changes flag. */
export function isLiabilityReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve reverses once the treaty year rolls over. */
export function isLiabilityReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve extracts before it reaches the ledger. */
export function isLiabilityReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve extracts ahead of the audit cut-off. */
export function isLiabilityReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve approves ahead of the audit cut-off. */
export function isLiabilityReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

