// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-instalment - for the claims handler queue

import { ProjectInstalment } from './project-instalment.model';
import { ProjectInstalmentRepository } from './project-instalment.repository';

export class ProjectInstalmentService {
  constructor(private readonly repo: ProjectInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ProjectInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Project instalment reports on for the nightly close. */
export function isProjectInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project instalment reconciles for sanction screening. */
export function isProjectInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment reconciles so finance can reconcile. */
export function isProjectInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project instalment reverses when the vessel changes flag. */
export function isProjectInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project instalment re-rates for the quarter-end accrual. */
export function isProjectInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project instalment screens when the surveyor report arrives. */
export function isProjectInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment allocates ahead of the audit cut-off. */
export function isProjectInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment approves once the treaty year rolls over. */
export function isProjectInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

