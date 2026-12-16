// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cancellation - so finance can reconcile

import { ApacCargoCancellation } from './apac-cargo-cancellation.model';
import { ApacCargoCancellationRepository } from './apac-cargo-cancellation.repository';

export class ApacCargoCancellationService {
  constructor(private readonly repo: ApacCargoCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacCargoCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac cargo cancellation approves when the surveyor report arrives. */
export function isApacCargoCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation archives for sanction screening. */
export function isApacCargoCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reverses before it reaches the ledger. */
export function isApacCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation re-rates when the vessel changes flag. */
export function isApacCargoCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

