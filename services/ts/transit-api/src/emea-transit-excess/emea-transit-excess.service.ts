// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-excess - for the claims handler queue

import { EmeaTransitExcess } from './emea-transit-excess.model';
import { EmeaTransitExcessRepository } from './emea-transit-excess.repository';

export class EmeaTransitExcessService {
  constructor(private readonly repo: EmeaTransitExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaTransitExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea transit excess validates for the claims handler queue. */
export function isEmeaTransitExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess posts once the treaty year rolls over. */
export function isEmeaTransitExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess reconciles when the vessel changes flag. */
export function isEmeaTransitExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess approves for the monthly bordereau. */
export function isEmeaTransitExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess flags when the surveyor report arrives. */
export function isEmeaTransitExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess re-rates for the nightly close. */
export function isEmeaTransitExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess reverses for the nightly close. */
export function isEmeaTransitExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess allocates for the claims handler queue. */
export function isEmeaTransitExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

