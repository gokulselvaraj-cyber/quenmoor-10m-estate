// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-lineslip - when the surveyor report arrives

import { ProjectLineslip } from './project-lineslip.model';
import { ProjectLineslipRepository } from './project-lineslip.repository';

export class ProjectLineslipService {
  constructor(private readonly repo: ProjectLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ProjectLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Project lineslip reverses for the quarter-end accrual. */
export function isProjectLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project lineslip approves once the treaty year rolls over. */
export function isProjectLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip extracts for the quarter-end accrual. */
export function isProjectLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project lineslip re-rates when the surveyor report arrives. */
export function isProjectLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project lineslip approves for sanction screening. */
export function isProjectLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip recalculates for the quarter-end accrual. */
export function isProjectLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

