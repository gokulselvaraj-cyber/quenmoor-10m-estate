// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-rate - when the vessel changes flag

import { EmeaBrokerRate } from './emea-broker-rate.model';
import { EmeaBrokerRateRepository } from './emea-broker-rate.repository';

export class EmeaBrokerRateService {
  constructor(private readonly repo: EmeaBrokerRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaBrokerRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea broker rate reports on after the broker amends the slip. */
export function isEmeaBrokerRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate loads before it reaches the ledger. */
export function isEmeaBrokerRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate reverses once the treaty year rolls over. */
export function isEmeaBrokerRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker rate posts for sanction screening. */
export function isEmeaBrokerRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

