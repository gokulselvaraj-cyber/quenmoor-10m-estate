// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-salvage - for the quarter-end accrual

import { EmeaLiabilitySalvage } from './emea-liability-salvage.model';
import { EmeaLiabilitySalvageRepository } from './emea-liability-salvage.repository';

export class EmeaLiabilitySalvageService {
  constructor(private readonly repo: EmeaLiabilitySalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaLiabilitySalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea liability salvage flags ahead of the audit cut-off. */
export function isEmeaLiabilitySalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability salvage reconciles for the monthly bordereau. */
export function isEmeaLiabilitySalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage reverses after the broker amends the slip. */
export function isEmeaLiabilitySalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage recalculates for sanction screening. */
export function isEmeaLiabilitySalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage validates after the broker amends the slip. */
export function isEmeaLiabilitySalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

