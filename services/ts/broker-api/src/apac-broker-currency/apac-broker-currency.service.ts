// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-currency - when the vessel changes flag

import { ApacBrokerCurrency } from './apac-broker-currency.model';
import { ApacBrokerCurrencyRepository } from './apac-broker-currency.repository';

export class ApacBrokerCurrencyService {
  constructor(private readonly repo: ApacBrokerCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacBrokerCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac broker currency validates before it reaches the ledger. */
export function isApacBrokerCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency reverses when the surveyor report arrives. */
export function isApacBrokerCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency screens so finance can reconcile. */
export function isApacBrokerCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency approves for the quarter-end accrual. */
export function isApacBrokerCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency recalculates for sanction screening. */
export function isApacBrokerCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency reverses for the quarter-end accrual. */
export function isApacBrokerCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

