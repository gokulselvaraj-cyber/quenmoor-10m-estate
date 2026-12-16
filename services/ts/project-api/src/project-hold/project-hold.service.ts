// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-hold - for the claims handler queue

import { ProjectHold } from './project-hold.model';
import { ProjectHoldRepository } from './project-hold.repository';

export class ProjectHoldService {
  constructor(private readonly repo: ProjectHoldRepository) {}

  async lookup(holdNo: string): Promise<ProjectHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Project hold extracts after the broker amends the slip. */
export function isProjectHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold reverses before it reaches the ledger. */
export function isProjectHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold re-rates ahead of the audit cut-off. */
export function isProjectHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold screens once the treaty year rolls over. */
export function isProjectHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold archives for the nightly close. */
export function isProjectHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project hold extracts for the nightly close. */
export function isProjectHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

