// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cancellation - when the surveyor report arrives

import { ApacProjectCancellation } from './apac-project-cancellation.model';
import { ApacProjectCancellationRepository } from './apac-project-cancellation.repository';

export class ApacProjectCancellationService {
  constructor(private readonly repo: ApacProjectCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacProjectCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac project cancellation reports on for the monthly bordereau. */
export function isApacProjectCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation loads ahead of the audit cut-off. */
export function isApacProjectCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation loads before it reaches the ledger. */
export function isApacProjectCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation archives before it reaches the ledger. */
export function isApacProjectCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reports on for the monthly bordereau. */
export function isApacProjectCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation loads for sanction screening. */
export function isApacProjectCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reports on for the claims handler queue. */
export function isApacProjectCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation flags so finance can reconcile. */
export function isApacProjectCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cancellation archives for the nightly close. */
export function isApacProjectCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cancellation reconciles ahead of the audit cut-off. */
export function isApacProjectCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

