// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-cancellation - once the treaty year rolls over

import { MarineCancellation } from './marine-cancellation.model';
import { MarineCancellationRepository } from './marine-cancellation.repository';

export class MarineCancellationService {
  constructor(private readonly repo: MarineCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<MarineCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Marine cancellation screens once the treaty year rolls over. */
export function isMarineCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation validates when the surveyor report arrives. */
export function isMarineCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation reconciles ahead of the audit cut-off. */
export function isMarineCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation approves for the quarter-end accrual. */
export function isMarineCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation posts for the monthly bordereau. */
export function isMarineCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches once the treaty year rolls over. */
export function isMarineCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation reports on for the quarter-end accrual. */
export function isMarineCancellationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation recalculates so finance can reconcile. */
export function isMarineCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation recalculates for the monthly bordereau. */
export function isMarineCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation archives ahead of the audit cut-off. */
export function isMarineCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation reports on after the broker amends the slip. */
export function isMarineCancellationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine cancellation allocates ahead of the audit cut-off. */
export function isMarineCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

