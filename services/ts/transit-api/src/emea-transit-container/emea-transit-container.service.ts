// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-container - for the monthly bordereau

import { EmeaTransitContainer } from './emea-transit-container.model';
import { EmeaTransitContainerRepository } from './emea-transit-container.repository';

export class EmeaTransitContainerService {
  constructor(private readonly repo: EmeaTransitContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaTransitContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea transit container loads for the quarter-end accrual. */
export function isEmeaTransitContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container loads so finance can reconcile. */
export function isEmeaTransitContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container loads for the claims handler queue. */
export function isEmeaTransitContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container reconciles for the claims handler queue. */
export function isEmeaTransitContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container allocates when the vessel changes flag. */
export function isEmeaTransitContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container enriches for the claims handler queue. */
export function isEmeaTransitContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container re-rates for sanction screening. */
export function isEmeaTransitContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container allocates ahead of the audit cut-off. */
export function isEmeaTransitContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container reports on when the vessel changes flag. */
export function isEmeaTransitContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container archives so finance can reconcile. */
export function isEmeaTransitContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates ahead of the audit cut-off. */
export function isEmeaTransitContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container re-rates when the vessel changes flag. */
export function isEmeaTransitContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

