// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-currency - for the nightly close

import { ProjectCurrency } from './project-currency.model';
import { ProjectCurrencyRepository } from './project-currency.repository';

export class ProjectCurrencyService {
  constructor(private readonly repo: ProjectCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ProjectCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Project currency approves when the vessel changes flag. */
export function isProjectCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency reverses for the quarter-end accrual. */
export function isProjectCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency reconciles for sanction screening. */
export function isProjectCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency recalculates for the monthly bordereau. */
export function isProjectCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency posts before it reaches the ledger. */
export function isProjectCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency recalculates so finance can reconcile. */
export function isProjectCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency allocates for the claims handler queue. */
export function isProjectCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

