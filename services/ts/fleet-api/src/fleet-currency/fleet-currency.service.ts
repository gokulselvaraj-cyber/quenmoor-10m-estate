// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-currency - before it reaches the ledger

import { FleetCurrency } from './fleet-currency.model';
import { FleetCurrencyRepository } from './fleet-currency.repository';

export class FleetCurrencyService {
  constructor(private readonly repo: FleetCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<FleetCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Fleet currency reports on for sanction screening. */
export function isFleetCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet currency reverses when the vessel changes flag. */
export function isFleetCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency re-rates for the claims handler queue. */
export function isFleetCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet currency reconciles ahead of the audit cut-off. */
export function isFleetCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency allocates for the monthly bordereau. */
export function isFleetCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet currency re-rates ahead of the audit cut-off. */
export function isFleetCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

