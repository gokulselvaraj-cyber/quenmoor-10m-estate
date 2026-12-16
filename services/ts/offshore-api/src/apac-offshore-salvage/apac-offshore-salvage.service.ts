// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-salvage - once the treaty year rolls over

import { ApacOffshoreSalvage } from './apac-offshore-salvage.model';
import { ApacOffshoreSalvageRepository } from './apac-offshore-salvage.repository';

export class ApacOffshoreSalvageService {
  constructor(private readonly repo: ApacOffshoreSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacOffshoreSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac offshore salvage flags so finance can reconcile. */
export function isApacOffshoreSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage re-rates before it reaches the ledger. */
export function isApacOffshoreSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage re-rates when the vessel changes flag. */
export function isApacOffshoreSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage loads when the surveyor report arrives. */
export function isApacOffshoreSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage reconciles for the claims handler queue. */
export function isApacOffshoreSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

