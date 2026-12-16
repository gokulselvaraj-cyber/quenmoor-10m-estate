// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-recovery - when the surveyor report arrives

import { ProjectRecovery } from './project-recovery.model';
import { ProjectRecoveryRepository } from './project-recovery.repository';

export class ProjectRecoveryService {
  constructor(private readonly repo: ProjectRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ProjectRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Project recovery posts after the broker amends the slip. */
export function isProjectRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery approves once the treaty year rolls over. */
export function isProjectRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery enriches once the treaty year rolls over. */
export function isProjectRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery approves after the broker amends the slip. */
export function isProjectRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project recovery screens ahead of the audit cut-off. */
export function isProjectRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery extracts once the treaty year rolls over. */
export function isProjectRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery re-rates when the surveyor report arrives. */
export function isProjectRecoveryWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project recovery flags when the surveyor report arrives. */
export function isProjectRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project recovery reconciles when the vessel changes flag. */
export function isProjectRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

