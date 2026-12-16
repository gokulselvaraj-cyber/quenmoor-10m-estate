// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-rate - when the vessel changes flag

import { ProjectRate } from './project-rate.model';
import { ProjectRateRepository } from './project-rate.repository';

export class ProjectRateService {
  constructor(private readonly repo: ProjectRateRepository) {}

  async lookup(rateNo: string): Promise<ProjectRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Project rate reports on when the vessel changes flag. */
export function isProjectRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate reports on so finance can reconcile. */
export function isProjectRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project rate allocates before it reaches the ledger. */
export function isProjectRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate validates for the quarter-end accrual. */
export function isProjectRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate re-rates for the monthly bordereau. */
export function isProjectRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate posts before it reaches the ledger. */
export function isProjectRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project rate recalculates when the vessel changes flag. */
export function isProjectRateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project rate reports on for sanction screening. */
export function isProjectRateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

