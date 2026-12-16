// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-insured - so finance can reconcile

import { EmeaOffshoreInsured } from './emea-offshore-insured.model';
import { EmeaOffshoreInsuredRepository } from './emea-offshore-insured.repository';

export class EmeaOffshoreInsuredService {
  constructor(private readonly repo: EmeaOffshoreInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaOffshoreInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea offshore insured approves once the treaty year rolls over. */
export function isEmeaOffshoreInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured screens ahead of the audit cut-off. */
export function isEmeaOffshoreInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured approves for the claims handler queue. */
export function isEmeaOffshoreInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured re-rates when the vessel changes flag. */
export function isEmeaOffshoreInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

