// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-retrocession - so finance can reconcile

import { EmeaLiabilityRetrocession } from './emea-liability-retrocession.model';
import { EmeaLiabilityRetrocessionRepository } from './emea-liability-retrocession.repository';

export class EmeaLiabilityRetrocessionService {
  constructor(private readonly repo: EmeaLiabilityRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaLiabilityRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea liability retrocession loads once the treaty year rolls over. */
export function isEmeaLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession reverses so finance can reconcile. */
export function isEmeaLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession validates for the quarter-end accrual. */
export function isEmeaLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession posts once the treaty year rolls over. */
export function isEmeaLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession allocates when the vessel changes flag. */
export function isEmeaLiabilityRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

