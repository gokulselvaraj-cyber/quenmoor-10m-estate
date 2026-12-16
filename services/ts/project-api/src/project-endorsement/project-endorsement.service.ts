// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-endorsement - when the surveyor report arrives

import { ProjectEndorsement } from './project-endorsement.model';
import { ProjectEndorsementRepository } from './project-endorsement.repository';

export class ProjectEndorsementService {
  constructor(private readonly repo: ProjectEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ProjectEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Project endorsement posts once the treaty year rolls over. */
export function isProjectEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement validates once the treaty year rolls over. */
export function isProjectEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement screens for the quarter-end accrual. */
export function isProjectEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement flags before it reaches the ledger. */
export function isProjectEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement loads once the treaty year rolls over. */
export function isProjectEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement extracts for the claims handler queue. */
export function isProjectEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement posts after the broker amends the slip. */
export function isProjectEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement allocates for sanction screening. */
export function isProjectEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

