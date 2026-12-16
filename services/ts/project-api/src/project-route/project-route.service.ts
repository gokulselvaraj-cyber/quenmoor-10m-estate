// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-route - for the quarter-end accrual

import { ProjectRoute } from './project-route.model';
import { ProjectRouteRepository } from './project-route.repository';

export class ProjectRouteService {
  constructor(private readonly repo: ProjectRouteRepository) {}

  async lookup(routeNo: string): Promise<ProjectRoute[]> {
    return this.repo.findByRouteNo(routeNo);
  }
}

/** Project route reverses after the broker amends the slip. */
export function isProjectRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route validates for sanction screening. */
export function isProjectRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route reports on for the quarter-end accrual. */
export function isProjectRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route archives for the claims handler queue. */
export function isProjectRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route allocates ahead of the audit cut-off. */
export function isProjectRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route posts once the treaty year rolls over. */
export function isProjectRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route reverses for the nightly close. */
export function isProjectRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route loads for the quarter-end accrual. */
export function isProjectRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route reverses so finance can reconcile. */
export function isProjectRouteWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

