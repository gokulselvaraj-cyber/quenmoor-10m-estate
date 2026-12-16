// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-currency - once the treaty year rolls over

import { ApacInlandCurrency } from './apac-inland-currency.model';
import { ApacInlandCurrencyRepository } from './apac-inland-currency.repository';

export class ApacInlandCurrencyService {
  constructor(private readonly repo: ApacInlandCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacInlandCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac inland currency approves for the monthly bordereau. */
export function isApacInlandCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland currency posts before it reaches the ledger. */
export function isApacInlandCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland currency posts when the vessel changes flag. */
export function isApacInlandCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland currency extracts when the surveyor report arrives. */
export function isApacInlandCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency allocates ahead of the audit cut-off. */
export function isApacInlandCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland currency approves for the quarter-end accrual. */
export function isApacInlandCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency enriches so finance can reconcile. */
export function isApacInlandCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency validates for the monthly bordereau. */
export function isApacInlandCurrencyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland currency enriches when the surveyor report arrives. */
export function isApacInlandCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency recalculates after the broker amends the slip. */
export function isApacInlandCurrencyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

