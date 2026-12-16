// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-warranty - once the treaty year rolls over

import { ProjectWarranty } from './project-warranty.model';
import { ProjectWarrantyRepository } from './project-warranty.repository';

export class ProjectWarrantyService {
  constructor(private readonly repo: ProjectWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ProjectWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Project warranty approves for the nightly close. */
export function isProjectWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty screens when the surveyor report arrives. */
export function isProjectWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty re-rates for the claims handler queue. */
export function isProjectWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty re-rates for the claims handler queue. */
export function isProjectWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty reports on so finance can reconcile. */
export function isProjectWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty archives before it reaches the ledger. */
export function isProjectWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project warranty loads for sanction screening. */
export function isProjectWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty validates for the quarter-end accrual. */
export function isProjectWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

