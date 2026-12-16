// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-accumulation - when the vessel changes flag

import { ApacTransitAccumulation } from './apac-transit-accumulation.model';
import { ApacTransitAccumulationRepository } from './apac-transit-accumulation.repository';

export class ApacTransitAccumulationService {
  constructor(private readonly repo: ApacTransitAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacTransitAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac transit accumulation posts for the nightly close. */
export function isApacTransitAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation allocates so finance can reconcile. */
export function isApacTransitAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation extracts for the quarter-end accrual. */
export function isApacTransitAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation enriches for the claims handler queue. */
export function isApacTransitAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation flags so finance can reconcile. */
export function isApacTransitAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

