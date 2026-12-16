// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cancellation - when the vessel changes flag

import { ProjectCancellation } from './project-cancellation.model';
import { ProjectCancellationRepository } from './project-cancellation.repository';

export class ProjectCancellationService {
  constructor(private readonly repo: ProjectCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ProjectCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Project cancellation allocates for the claims handler queue. */
export function isProjectCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cancellation reverses once the treaty year rolls over. */
export function isProjectCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation enriches for the quarter-end accrual. */
export function isProjectCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cancellation flags for the claims handler queue. */
export function isProjectCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation allocates for the quarter-end accrual. */
export function isProjectCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation validates for sanction screening. */
export function isProjectCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cancellation approves once the treaty year rolls over. */
export function isProjectCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cancellation re-rates when the surveyor report arrives. */
export function isProjectCancellationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation enriches after the broker amends the slip. */
export function isProjectCancellationWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation archives for the quarter-end accrual. */
export function isProjectCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation re-rates for the nightly close. */
export function isProjectCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cancellation allocates when the surveyor report arrives. */
export function isProjectCancellationWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation reports on before it reaches the ledger. */
export function isProjectCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation posts ahead of the audit cut-off. */
export function isProjectCancellationWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

