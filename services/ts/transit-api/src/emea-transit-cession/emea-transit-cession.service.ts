// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cession - so finance can reconcile

import { EmeaTransitCession } from './emea-transit-cession.model';
import { EmeaTransitCessionRepository } from './emea-transit-cession.repository';

export class EmeaTransitCessionService {
  constructor(private readonly repo: EmeaTransitCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaTransitCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea transit cession validates ahead of the audit cut-off. */
export function isEmeaTransitCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession reconciles when the vessel changes flag. */
export function isEmeaTransitCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates once the treaty year rolls over. */
export function isEmeaTransitCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession enriches once the treaty year rolls over. */
export function isEmeaTransitCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

