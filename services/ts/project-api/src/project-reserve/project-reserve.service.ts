// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reserve - when the vessel changes flag

import { ProjectReserve } from './project-reserve.model';
import { ProjectReserveRepository } from './project-reserve.repository';

export class ProjectReserveService {
  constructor(private readonly repo: ProjectReserveRepository) {}

  async lookup(reserveNo: string): Promise<ProjectReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Project reserve reports on for the quarter-end accrual. */
export function isProjectReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve reconciles after the broker amends the slip. */
export function isProjectReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reserve allocates when the surveyor report arrives. */
export function isProjectReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reserve screens when the vessel changes flag. */
export function isProjectReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reserve enriches ahead of the audit cut-off. */
export function isProjectReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reserve approves when the surveyor report arrives. */
export function isProjectReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reserve loads for the monthly bordereau. */
export function isProjectReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

