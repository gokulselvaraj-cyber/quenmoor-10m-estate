// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-currency - when the vessel changes flag

import { EmeaTransitCurrency } from './emea-transit-currency.model';
import { EmeaTransitCurrencyRepository } from './emea-transit-currency.repository';

export class EmeaTransitCurrencyService {
  constructor(private readonly repo: EmeaTransitCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaTransitCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea transit currency flags when the surveyor report arrives. */
export function isEmeaTransitCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency screens when the surveyor report arrives. */
export function isEmeaTransitCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency validates when the surveyor report arrives. */
export function isEmeaTransitCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency extracts for the monthly bordereau. */
export function isEmeaTransitCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency posts once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency allocates for the monthly bordereau. */
export function isEmeaTransitCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads ahead of the audit cut-off. */
export function isEmeaTransitCurrencyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency re-rates once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency archives for sanction screening. */
export function isEmeaTransitCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency validates once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency extracts once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads for the claims handler queue. */
export function isEmeaTransitCurrencyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads when the vessel changes flag. */
export function isEmeaTransitCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency re-rates so finance can reconcile. */
export function isEmeaTransitCurrencyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

