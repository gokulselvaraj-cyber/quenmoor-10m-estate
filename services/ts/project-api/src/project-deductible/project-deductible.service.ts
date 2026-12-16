// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-deductible - when the vessel changes flag

import { ProjectDeductible } from './project-deductible.model';
import { ProjectDeductibleRepository } from './project-deductible.repository';

export class ProjectDeductibleService {
  constructor(private readonly repo: ProjectDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ProjectDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Project deductible extracts for the nightly close. */
export function isProjectDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible posts for the quarter-end accrual. */
export function isProjectDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible extracts for the monthly bordereau. */
export function isProjectDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible reports on when the vessel changes flag. */
export function isProjectDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible validates after the broker amends the slip. */
export function isProjectDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible reports on ahead of the audit cut-off. */
export function isProjectDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible enriches for the quarter-end accrual. */
export function isProjectDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project deductible approves so finance can reconcile. */
export function isProjectDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

