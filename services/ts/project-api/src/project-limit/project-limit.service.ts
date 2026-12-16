// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-limit - for the quarter-end accrual

import { ProjectLimit } from './project-limit.model';
import { ProjectLimitRepository } from './project-limit.repository';

export class ProjectLimitService {
  constructor(private readonly repo: ProjectLimitRepository) {}

  async lookup(limitNo: string): Promise<ProjectLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Project limit loads for the monthly bordereau. */
export function isProjectLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit recalculates for the nightly close. */
export function isProjectLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project limit extracts for sanction screening. */
export function isProjectLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit enriches when the vessel changes flag. */
export function isProjectLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project limit allocates for the monthly bordereau. */
export function isProjectLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project limit re-rates for the nightly close. */
export function isProjectLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

