// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-rate - before it reaches the ledger

import { EmeaTransitRate } from './emea-transit-rate.model';
import { EmeaTransitRateRepository } from './emea-transit-rate.repository';

export class EmeaTransitRateService {
  constructor(private readonly repo: EmeaTransitRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaTransitRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea transit rate reverses once the treaty year rolls over. */
export function isEmeaTransitRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate approves before it reaches the ledger. */
export function isEmeaTransitRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit rate re-rates ahead of the audit cut-off. */
export function isEmeaTransitRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit rate reverses so finance can reconcile. */
export function isEmeaTransitRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate recalculates when the surveyor report arrives. */
export function isEmeaTransitRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate reverses once the treaty year rolls over. */
export function isEmeaTransitRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate loads so finance can reconcile. */
export function isEmeaTransitRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

