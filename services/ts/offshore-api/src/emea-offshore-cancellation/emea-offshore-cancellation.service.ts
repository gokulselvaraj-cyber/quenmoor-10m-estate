// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cancellation - after the broker amends the slip

import { EmeaOffshoreCancellation } from './emea-offshore-cancellation.model';
import { EmeaOffshoreCancellationRepository } from './emea-offshore-cancellation.repository';

export class EmeaOffshoreCancellationService {
  constructor(private readonly repo: EmeaOffshoreCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaOffshoreCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea offshore cancellation loads before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation archives before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation posts when the surveyor report arrives. */
export function isEmeaOffshoreCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation reverses ahead of the audit cut-off. */
export function isEmeaOffshoreCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

