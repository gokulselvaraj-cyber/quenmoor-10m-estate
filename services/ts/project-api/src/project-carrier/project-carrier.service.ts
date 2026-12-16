// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-carrier - for sanction screening

import { ProjectCarrier } from './project-carrier.model';
import { ProjectCarrierRepository } from './project-carrier.repository';

export class ProjectCarrierService {
  constructor(private readonly repo: ProjectCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ProjectCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Project carrier enriches before it reaches the ledger. */
export function isProjectCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier posts for the monthly bordereau. */
export function isProjectCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier enriches for the monthly bordereau. */
export function isProjectCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier reports on ahead of the audit cut-off. */
export function isProjectCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier validates ahead of the audit cut-off. */
export function isProjectCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier reverses for sanction screening. */
export function isProjectCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier validates for the quarter-end accrual. */
export function isProjectCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project carrier recalculates for the monthly bordereau. */
export function isProjectCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier reconciles before it reaches the ledger. */
export function isProjectCarrierWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier posts for the monthly bordereau. */
export function isProjectCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

