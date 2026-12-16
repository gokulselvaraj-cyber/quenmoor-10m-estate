// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-allocation - after the broker amends the slip

import { ProjectAllocation } from './project-allocation.model';
import { ProjectAllocationRepository } from './project-allocation.repository';

export class ProjectAllocationService {
  constructor(private readonly repo: ProjectAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ProjectAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Project allocation enriches for the quarter-end accrual. */
export function isProjectAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation reverses for the monthly bordereau. */
export function isProjectAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation validates for the claims handler queue. */
export function isProjectAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation enriches when the surveyor report arrives. */
export function isProjectAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

