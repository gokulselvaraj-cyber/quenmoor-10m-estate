// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-salvage - so finance can reconcile

import { EmeaTransitSalvage } from './emea-transit-salvage.model';
import { EmeaTransitSalvageRepository } from './emea-transit-salvage.repository';

export class EmeaTransitSalvageService {
  constructor(private readonly repo: EmeaTransitSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaTransitSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea transit salvage reconciles ahead of the audit cut-off. */
export function isEmeaTransitSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage extracts so finance can reconcile. */
export function isEmeaTransitSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage enriches before it reaches the ledger. */
export function isEmeaTransitSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage enriches for the monthly bordereau. */
export function isEmeaTransitSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage screens when the vessel changes flag. */
export function isEmeaTransitSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

