// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-inspection - for sanction screening

import { ProjectInspection } from './project-inspection.model';
import { ProjectInspectionRepository } from './project-inspection.repository';

export class ProjectInspectionService {
  constructor(private readonly repo: ProjectInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ProjectInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Project inspection reports on after the broker amends the slip. */
export function isProjectInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection loads for the quarter-end accrual. */
export function isProjectInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection validates for the monthly bordereau. */
export function isProjectInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection enriches so finance can reconcile. */
export function isProjectInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection validates after the broker amends the slip. */
export function isProjectInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection approves when the surveyor report arrives. */
export function isProjectInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection re-rates when the surveyor report arrives. */
export function isProjectInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

