// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-currency - for the claims handler queue

import { LiabilityCurrency } from './liability-currency.model';
import { LiabilityCurrencyRepository } from './liability-currency.repository';

export class LiabilityCurrencyService {
  constructor(private readonly repo: LiabilityCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<LiabilityCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Liability currency posts when the surveyor report arrives. */
export function isLiabilityCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency loads for the monthly bordereau. */
export function isLiabilityCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency reconciles when the vessel changes flag. */
export function isLiabilityCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency recalculates so finance can reconcile. */
export function isLiabilityCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency extracts for the claims handler queue. */
export function isLiabilityCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency reconciles so finance can reconcile. */
export function isLiabilityCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency reconciles ahead of the audit cut-off. */
export function isLiabilityCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency loads for the monthly bordereau. */
export function isLiabilityCurrencyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency reverses when the surveyor report arrives. */
export function isLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency flags after the broker amends the slip. */
export function isLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency reverses after the broker amends the slip. */
export function isLiabilityCurrencyWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency reverses so finance can reconcile. */
export function isLiabilityCurrencyWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

