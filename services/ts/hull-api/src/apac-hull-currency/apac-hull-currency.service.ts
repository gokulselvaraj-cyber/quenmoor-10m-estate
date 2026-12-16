// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-currency - for the quarter-end accrual

import { ApacHullCurrency } from './apac-hull-currency.model';
import { ApacHullCurrencyRepository } from './apac-hull-currency.repository';

export class ApacHullCurrencyService {
  constructor(private readonly repo: ApacHullCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacHullCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac hull currency flags before it reaches the ledger. */
export function isApacHullCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency screens for the claims handler queue. */
export function isApacHullCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency reports on for the monthly bordereau. */
export function isApacHullCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency posts for the monthly bordereau. */
export function isApacHullCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency loads for the monthly bordereau. */
export function isApacHullCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency reverses when the vessel changes flag. */
export function isApacHullCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull currency recalculates after the broker amends the slip. */
export function isApacHullCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency validates for the quarter-end accrual. */
export function isApacHullCurrencyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull currency allocates before it reaches the ledger. */
export function isApacHullCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency extracts once the treaty year rolls over. */
export function isApacHullCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency validates for the claims handler queue. */
export function isApacHullCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency reverses for the monthly bordereau. */
export function isApacHullCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

