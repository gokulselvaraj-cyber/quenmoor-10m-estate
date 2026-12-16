// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-condition - so finance can reconcile

import { ProjectCondition } from './project-condition.model';
import { ProjectConditionRepository } from './project-condition.repository';

export class ProjectConditionService {
  constructor(private readonly repo: ProjectConditionRepository) {}

  async lookup(conditionNo: string): Promise<ProjectCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Project condition re-rates once the treaty year rolls over. */
export function isProjectConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition approves for the monthly bordereau. */
export function isProjectConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project condition archives for sanction screening. */
export function isProjectConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition reports on for the monthly bordereau. */
export function isProjectConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project condition screens once the treaty year rolls over. */
export function isProjectConditionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition validates after the broker amends the slip. */
export function isProjectConditionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

