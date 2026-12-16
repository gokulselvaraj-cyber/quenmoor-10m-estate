// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exclusion - for the monthly bordereau

import { ProjectExclusion } from './project-exclusion.model';
import { ProjectExclusionRepository } from './project-exclusion.repository';

export class ProjectExclusionService {
  constructor(private readonly repo: ProjectExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ProjectExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Project exclusion archives for sanction screening. */
export function isProjectExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion extracts so finance can reconcile. */
export function isProjectExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion flags when the surveyor report arrives. */
export function isProjectExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion reverses once the treaty year rolls over. */
export function isProjectExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion extracts so finance can reconcile. */
export function isProjectExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion archives when the vessel changes flag. */
export function isProjectExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion screens after the broker amends the slip. */
export function isProjectExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion flags for the monthly bordereau. */
export function isProjectExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

