// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cancellation - so finance can reconcile

import { ApacInlandCancellation } from './apac-inland-cancellation.model';
import { ApacInlandCancellationRepository } from './apac-inland-cancellation.repository';

export class ApacInlandCancellationService {
  constructor(private readonly repo: ApacInlandCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacInlandCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac inland cancellation flags for the nightly close. */
export function isApacInlandCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reconciles before it reaches the ledger. */
export function isApacInlandCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation screens for the monthly bordereau. */
export function isApacInlandCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation loads ahead of the audit cut-off. */
export function isApacInlandCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reverses when the vessel changes flag. */
export function isApacInlandCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation posts before it reaches the ledger. */
export function isApacInlandCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation posts for the claims handler queue. */
export function isApacInlandCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation archives after the broker amends the slip. */
export function isApacInlandCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation allocates for sanction screening. */
export function isApacInlandCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation recalculates when the vessel changes flag. */
export function isApacInlandCancellationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reverses ahead of the audit cut-off. */
export function isApacInlandCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reports on for sanction screening. */
export function isApacInlandCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

