// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-salvage - when the vessel changes flag

import { EmeaOffshoreSalvage } from './emea-offshore-salvage.model';
import { EmeaOffshoreSalvageRepository } from './emea-offshore-salvage.repository';

export class EmeaOffshoreSalvageService {
  constructor(private readonly repo: EmeaOffshoreSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaOffshoreSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea offshore salvage extracts after the broker amends the slip. */
export function isEmeaOffshoreSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage extracts after the broker amends the slip. */
export function isEmeaOffshoreSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage validates for the quarter-end accrual. */
export function isEmeaOffshoreSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage posts so finance can reconcile. */
export function isEmeaOffshoreSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

