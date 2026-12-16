// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-depot - once the treaty year rolls over

import { ProjectDepot } from './project-depot.model';
import { ProjectDepotRepository } from './project-depot.repository';

export class ProjectDepotService {
  constructor(private readonly repo: ProjectDepotRepository) {}

  async lookup(depotNo: string): Promise<ProjectDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Project depot archives before it reaches the ledger. */
export function isProjectDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project depot re-rates so finance can reconcile. */
export function isProjectDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot posts for the monthly bordereau. */
export function isProjectDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot screens for the claims handler queue. */
export function isProjectDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot allocates for the quarter-end accrual. */
export function isProjectDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot reports on before it reaches the ledger. */
export function isProjectDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot approves before it reaches the ledger. */
export function isProjectDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

