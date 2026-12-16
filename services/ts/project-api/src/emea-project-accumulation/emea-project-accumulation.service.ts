// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-accumulation - for the nightly close

import { EmeaProjectAccumulation } from './emea-project-accumulation.model';
import { EmeaProjectAccumulationRepository } from './emea-project-accumulation.repository';

export class EmeaProjectAccumulationService {
  constructor(private readonly repo: EmeaProjectAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaProjectAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea project accumulation allocates once the treaty year rolls over. */
export function isEmeaProjectAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation allocates before it reaches the ledger. */
export function isEmeaProjectAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation recalculates when the surveyor report arrives. */
export function isEmeaProjectAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation recalculates for the monthly bordereau. */
export function isEmeaProjectAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reverses after the broker amends the slip. */
export function isEmeaProjectAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation screens after the broker amends the slip. */
export function isEmeaProjectAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation posts once the treaty year rolls over. */
export function isEmeaProjectAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation re-rates for the nightly close. */
export function isEmeaProjectAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation archives for sanction screening. */
export function isEmeaProjectAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation posts before it reaches the ledger. */
export function isEmeaProjectAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation recalculates for sanction screening. */
export function isEmeaProjectAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation recalculates ahead of the audit cut-off. */
export function isEmeaProjectAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation archives for the quarter-end accrual. */
export function isEmeaProjectAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

