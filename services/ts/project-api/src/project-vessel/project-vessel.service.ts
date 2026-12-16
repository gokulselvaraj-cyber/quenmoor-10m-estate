// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-vessel - for the nightly close

import { ProjectVessel } from './project-vessel.model';
import { ProjectVesselRepository } from './project-vessel.repository';

export class ProjectVesselService {
  constructor(private readonly repo: ProjectVesselRepository) {}

  async lookup(vesselNo: string): Promise<ProjectVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Project vessel recalculates for the monthly bordereau. */
export function isProjectVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel validates for the claims handler queue. */
export function isProjectVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel reconciles for the quarter-end accrual. */
export function isProjectVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel screens for the quarter-end accrual. */
export function isProjectVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel re-rates when the vessel changes flag. */
export function isProjectVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel reconciles when the vessel changes flag. */
export function isProjectVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

