// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-accumulation - for the quarter-end accrual

import { ApacHullAccumulation } from './apac-hull-accumulation.model';
import { ApacHullAccumulationRepository } from './apac-hull-accumulation.repository';

export class ApacHullAccumulationService {
  constructor(private readonly repo: ApacHullAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacHullAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac hull accumulation re-rates for the claims handler queue. */
export function isApacHullAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation flags for sanction screening. */
export function isApacHullAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation screens for the quarter-end accrual. */
export function isApacHullAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation approves when the vessel changes flag. */
export function isApacHullAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation archives once the treaty year rolls over. */
export function isApacHullAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation approves after the broker amends the slip. */
export function isApacHullAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation reverses when the surveyor report arrives. */
export function isApacHullAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation loads before it reaches the ledger. */
export function isApacHullAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation loads when the vessel changes flag. */
export function isApacHullAccumulationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation recalculates for the nightly close. */
export function isApacHullAccumulationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation archives when the vessel changes flag. */
export function isApacHullAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation loads for the quarter-end accrual. */
export function isApacHullAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation posts for sanction screening. */
export function isApacHullAccumulationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

