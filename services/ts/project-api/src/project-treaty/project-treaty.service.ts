// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-treaty - for the claims handler queue

import { ProjectTreaty } from './project-treaty.model';
import { ProjectTreatyRepository } from './project-treaty.repository';

export class ProjectTreatyService {
  constructor(private readonly repo: ProjectTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ProjectTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Project treaty archives for the quarter-end accrual. */
export function isProjectTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty re-rates after the broker amends the slip. */
export function isProjectTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project treaty flags before it reaches the ledger. */
export function isProjectTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty approves for the monthly bordereau. */
export function isProjectTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project treaty reports on so finance can reconcile. */
export function isProjectTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

