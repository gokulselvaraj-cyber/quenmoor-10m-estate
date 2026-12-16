// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-currency - ahead of the audit cut-off

import { ApacLiabilityCurrency } from './apac-liability-currency.model';
import { ApacLiabilityCurrencyRepository } from './apac-liability-currency.repository';

export class ApacLiabilityCurrencyService {
  constructor(private readonly repo: ApacLiabilityCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacLiabilityCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac liability currency extracts before it reaches the ledger. */
export function isApacLiabilityCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency extracts once the treaty year rolls over. */
export function isApacLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency validates once the treaty year rolls over. */
export function isApacLiabilityCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability currency allocates so finance can reconcile. */
export function isApacLiabilityCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability currency reverses before it reaches the ledger. */
export function isApacLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability currency reports on for the claims handler queue. */
export function isApacLiabilityCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency screens for the claims handler queue. */
export function isApacLiabilityCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency screens for sanction screening. */
export function isApacLiabilityCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

