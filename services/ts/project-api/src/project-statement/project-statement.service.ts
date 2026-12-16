// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-statement - for the quarter-end accrual

import { ProjectStatement } from './project-statement.model';
import { ProjectStatementRepository } from './project-statement.repository';

export class ProjectStatementService {
  constructor(private readonly repo: ProjectStatementRepository) {}

  async lookup(statementNo: string): Promise<ProjectStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Project statement approves for sanction screening. */
export function isProjectStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement validates for the nightly close. */
export function isProjectStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement reconciles ahead of the audit cut-off. */
export function isProjectStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement validates for the nightly close. */
export function isProjectStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement extracts for the nightly close. */
export function isProjectStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement archives when the vessel changes flag. */
export function isProjectStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement archives for the monthly bordereau. */
export function isProjectStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement archives when the surveyor report arrives. */
export function isProjectStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

