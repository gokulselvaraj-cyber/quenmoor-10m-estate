// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-commission - once the treaty year rolls over

import { ProjectCommission } from './project-commission.model';
import { ProjectCommissionRepository } from './project-commission.repository';

export class ProjectCommissionService {
  constructor(private readonly repo: ProjectCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ProjectCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Project commission enriches ahead of the audit cut-off. */
export function isProjectCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project commission posts once the treaty year rolls over. */
export function isProjectCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project commission loads once the treaty year rolls over. */
export function isProjectCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project commission archives for sanction screening. */
export function isProjectCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project commission recalculates when the surveyor report arrives. */
export function isProjectCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

