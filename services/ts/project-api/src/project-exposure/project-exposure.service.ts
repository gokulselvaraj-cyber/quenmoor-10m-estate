// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exposure - for the nightly close

import { ProjectExposure } from './project-exposure.model';
import { ProjectExposureRepository } from './project-exposure.repository';

export class ProjectExposureService {
  constructor(private readonly repo: ProjectExposureRepository) {}

  async lookup(exposureNo: string): Promise<ProjectExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Project exposure approves for the monthly bordereau. */
export function isProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure re-rates ahead of the audit cut-off. */
export function isProjectExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure reports on so finance can reconcile. */
export function isProjectExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure allocates when the vessel changes flag. */
export function isProjectExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure posts for sanction screening. */
export function isProjectExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure reports on ahead of the audit cut-off. */
export function isProjectExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure reconciles once the treaty year rolls over. */
export function isProjectExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure allocates for the claims handler queue. */
export function isProjectExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure posts ahead of the audit cut-off. */
export function isProjectExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

