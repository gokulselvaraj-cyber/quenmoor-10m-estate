// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-accumulation - for the monthly bordereau

import { ApacFleetAccumulation } from './apac-fleet-accumulation.model';
import { ApacFleetAccumulationRepository } from './apac-fleet-accumulation.repository';

export class ApacFleetAccumulationService {
  constructor(private readonly repo: ApacFleetAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacFleetAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac fleet accumulation loads when the vessel changes flag. */
export function isApacFleetAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation reconciles so finance can reconcile. */
export function isApacFleetAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation archives for sanction screening. */
export function isApacFleetAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation reverses when the vessel changes flag. */
export function isApacFleetAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation archives for the nightly close. */
export function isApacFleetAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation recalculates once the treaty year rolls over. */
export function isApacFleetAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation approves for sanction screening. */
export function isApacFleetAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation archives for the claims handler queue. */
export function isApacFleetAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation validates for the claims handler queue. */
export function isApacFleetAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

