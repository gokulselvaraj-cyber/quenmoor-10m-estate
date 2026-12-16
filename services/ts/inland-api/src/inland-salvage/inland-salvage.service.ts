// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-salvage - when the vessel changes flag

import { InlandSalvage } from './inland-salvage.model';
import { InlandSalvageRepository } from './inland-salvage.repository';

export class InlandSalvageService {
  constructor(private readonly repo: InlandSalvageRepository) {}

  async lookup(salvageNo: string): Promise<InlandSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Inland salvage enriches when the surveyor report arrives. */
export function isInlandSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage flags after the broker amends the slip. */
export function isInlandSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland salvage allocates ahead of the audit cut-off. */
export function isInlandSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland salvage reconciles so finance can reconcile. */
export function isInlandSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage reconciles ahead of the audit cut-off. */
export function isInlandSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

