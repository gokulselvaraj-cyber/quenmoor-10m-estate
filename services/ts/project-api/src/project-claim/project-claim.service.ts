// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-claim - for the nightly close

import { ProjectClaim } from './project-claim.model';
import { ProjectClaimRepository } from './project-claim.repository';

export class ProjectClaimService {
  constructor(private readonly repo: ProjectClaimRepository) {}

  async lookup(claimNo: string): Promise<ProjectClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Project claim archives for the monthly bordereau. */
export function isProjectClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim loads ahead of the audit cut-off. */
export function isProjectClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim archives for the claims handler queue. */
export function isProjectClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim reverses for the quarter-end accrual. */
export function isProjectClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim posts for the claims handler queue. */
export function isProjectClaimWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

