// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-accumulation - once the treaty year rolls over

import { EmeaMarineAccumulation } from './emea-marine-accumulation.model';
import { EmeaMarineAccumulationRepository } from './emea-marine-accumulation.repository';

export class EmeaMarineAccumulationService {
  constructor(private readonly repo: EmeaMarineAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaMarineAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea marine accumulation approves when the vessel changes flag. */
export function isEmeaMarineAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation reports on ahead of the audit cut-off. */
export function isEmeaMarineAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation posts for sanction screening. */
export function isEmeaMarineAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation approves ahead of the audit cut-off. */
export function isEmeaMarineAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

