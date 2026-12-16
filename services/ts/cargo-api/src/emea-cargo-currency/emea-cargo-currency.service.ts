// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-currency - ahead of the audit cut-off

import { EmeaCargoCurrency } from './emea-cargo-currency.model';
import { EmeaCargoCurrencyRepository } from './emea-cargo-currency.repository';

export class EmeaCargoCurrencyService {
  constructor(private readonly repo: EmeaCargoCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaCargoCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea cargo currency loads for sanction screening. */
export function isEmeaCargoCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo currency extracts for sanction screening. */
export function isEmeaCargoCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency reports on for sanction screening. */
export function isEmeaCargoCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency recalculates once the treaty year rolls over. */
export function isEmeaCargoCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency re-rates for the quarter-end accrual. */
export function isEmeaCargoCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo currency reverses for the nightly close. */
export function isEmeaCargoCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

