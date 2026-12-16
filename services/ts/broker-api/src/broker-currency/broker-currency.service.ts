// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-currency - before it reaches the ledger

import { BrokerCurrency } from './broker-currency.model';
import { BrokerCurrencyRepository } from './broker-currency.repository';

export class BrokerCurrencyService {
  constructor(private readonly repo: BrokerCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<BrokerCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Broker currency reconciles for the claims handler queue. */
export function isBrokerCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency validates for sanction screening. */
export function isBrokerCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency reconciles ahead of the audit cut-off. */
export function isBrokerCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency flags when the surveyor report arrives. */
export function isBrokerCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency approves for sanction screening. */
export function isBrokerCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency loads for the monthly bordereau. */
export function isBrokerCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency extracts for sanction screening. */
export function isBrokerCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency screens so finance can reconcile. */
export function isBrokerCurrencyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

