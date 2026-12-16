// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-port - so finance can reconcile

import { ProjectPort } from './project-port.model';
import { ProjectPortRepository } from './project-port.repository';

export class ProjectPortService {
  constructor(private readonly repo: ProjectPortRepository) {}

  async lookup(portNo: string): Promise<ProjectPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Project port allocates for sanction screening. */
export function isProjectPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port loads for the nightly close. */
export function isProjectPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port archives so finance can reconcile. */
export function isProjectPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port allocates so finance can reconcile. */
export function isProjectPortWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port re-rates so finance can reconcile. */
export function isProjectPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port archives when the vessel changes flag. */
export function isProjectPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port recalculates so finance can reconcile. */
export function isProjectPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

