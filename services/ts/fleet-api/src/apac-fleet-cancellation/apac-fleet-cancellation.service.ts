// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cancellation - so finance can reconcile

import { ApacFleetCancellation } from './apac-fleet-cancellation.model';
import { ApacFleetCancellationRepository } from './apac-fleet-cancellation.repository';

export class ApacFleetCancellationService {
  constructor(private readonly repo: ApacFleetCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacFleetCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac fleet cancellation archives once the treaty year rolls over. */
export function isApacFleetCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation allocates for the nightly close. */
export function isApacFleetCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation posts when the vessel changes flag. */
export function isApacFleetCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation loads when the vessel changes flag. */
export function isApacFleetCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation screens once the treaty year rolls over. */
export function isApacFleetCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation reconciles once the treaty year rolls over. */
export function isApacFleetCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation extracts once the treaty year rolls over. */
export function isApacFleetCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation flags so finance can reconcile. */
export function isApacFleetCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation posts ahead of the audit cut-off. */
export function isApacFleetCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation extracts for the nightly close. */
export function isApacFleetCancellationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation flags before it reaches the ledger. */
export function isApacFleetCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation enriches for the quarter-end accrual. */
export function isApacFleetCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

