// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-peril - so finance can reconcile

import { EmeaTransitPeril } from './emea-transit-peril.model';
import { EmeaTransitPerilRepository } from './emea-transit-peril.repository';

export class EmeaTransitPerilService {
  constructor(private readonly repo: EmeaTransitPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaTransitPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea transit peril validates when the vessel changes flag. */
export function isEmeaTransitPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril loads when the vessel changes flag. */
export function isEmeaTransitPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril reports on for sanction screening. */
export function isEmeaTransitPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril screens ahead of the audit cut-off. */
export function isEmeaTransitPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

