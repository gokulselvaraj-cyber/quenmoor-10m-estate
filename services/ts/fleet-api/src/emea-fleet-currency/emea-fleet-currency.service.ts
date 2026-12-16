// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - after the broker amends the slip

import { EmeaFleetCurrency } from './emea-fleet-currency.model';
import { EmeaFleetCurrencyRepository } from './emea-fleet-currency.repository';

export class EmeaFleetCurrencyService {
  constructor(private readonly repo: EmeaFleetCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaFleetCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea fleet currency reconciles when the surveyor report arrives. */
export function isEmeaFleetCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency allocates so finance can reconcile. */
export function isEmeaFleetCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency flags before it reaches the ledger. */
export function isEmeaFleetCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reports on before it reaches the ledger. */
export function isEmeaFleetCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles for sanction screening. */
export function isEmeaFleetCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates when the vessel changes flag. */
export function isEmeaFleetCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency re-rates once the treaty year rolls over. */
export function isEmeaFleetCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency archives for the claims handler queue. */
export function isEmeaFleetCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency enriches when the surveyor report arrives. */
export function isEmeaFleetCurrencyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

