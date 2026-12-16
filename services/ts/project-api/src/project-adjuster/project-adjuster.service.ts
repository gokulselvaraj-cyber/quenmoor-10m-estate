// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-adjuster - when the vessel changes flag

import { ProjectAdjuster } from './project-adjuster.model';
import { ProjectAdjusterRepository } from './project-adjuster.repository';

export class ProjectAdjusterService {
  constructor(private readonly repo: ProjectAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ProjectAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Project adjuster enriches for the monthly bordereau. */
export function isProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster loads for the claims handler queue. */
export function isProjectAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster allocates for the nightly close. */
export function isProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster reports on when the surveyor report arrives. */
export function isProjectAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster recalculates after the broker amends the slip. */
export function isProjectAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

