// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cancellation - for the claims handler queue

import { OffshoreCancellation } from './offshore-cancellation.model';
import { OffshoreCancellationRepository } from './offshore-cancellation.repository';

export class OffshoreCancellationService {
  constructor(private readonly repo: OffshoreCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<OffshoreCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Offshore cancellation flags for the monthly bordereau. */
export function isOffshoreCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation recalculates when the vessel changes flag. */
export function isOffshoreCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation screens when the surveyor report arrives. */
export function isOffshoreCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation enriches for the claims handler queue. */
export function isOffshoreCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation reports on for the quarter-end accrual. */
export function isOffshoreCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation extracts once the treaty year rolls over. */
export function isOffshoreCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation enriches once the treaty year rolls over. */
export function isOffshoreCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation loads ahead of the audit cut-off. */
export function isOffshoreCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation re-rates for the quarter-end accrual. */
export function isOffshoreCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

