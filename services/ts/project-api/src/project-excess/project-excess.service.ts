// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-excess - for the quarter-end accrual

import { ProjectExcess } from './project-excess.model';
import { ProjectExcessRepository } from './project-excess.repository';

export class ProjectExcessService {
  constructor(private readonly repo: ProjectExcessRepository) {}

  async lookup(excessNo: string): Promise<ProjectExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Project excess loads once the treaty year rolls over. */
export function isProjectExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project excess reconciles for the monthly bordereau. */
export function isProjectExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess recalculates for the claims handler queue. */
export function isProjectExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess posts so finance can reconcile. */
export function isProjectExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess approves for the claims handler queue. */
export function isProjectExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

