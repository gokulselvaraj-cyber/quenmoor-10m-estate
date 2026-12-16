// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-currency - for sanction screening

import { ApacOffshoreCurrency } from './apac-offshore-currency.model';
import { ApacOffshoreCurrencyRepository } from './apac-offshore-currency.repository';

export class ApacOffshoreCurrencyService {
  constructor(private readonly repo: ApacOffshoreCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacOffshoreCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac offshore currency loads so finance can reconcile. */
export function isApacOffshoreCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency flags for the claims handler queue. */
export function isApacOffshoreCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency approves before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency approves once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency posts when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reconciles after the broker amends the slip. */
export function isApacOffshoreCurrencyWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency approves for the quarter-end accrual. */
export function isApacOffshoreCurrencyWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reverses before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency flags once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reconciles ahead of the audit cut-off. */
export function isApacOffshoreCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency validates after the broker amends the slip. */
export function isApacOffshoreCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency flags so finance can reconcile. */
export function isApacOffshoreCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency flags when the surveyor report arrives. */
export function isApacOffshoreCurrencyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reports on for the nightly close. */
export function isApacOffshoreCurrencyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

