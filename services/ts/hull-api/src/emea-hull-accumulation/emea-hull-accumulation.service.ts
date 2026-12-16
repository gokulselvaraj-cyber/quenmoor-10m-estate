// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-accumulation - when the surveyor report arrives

import { EmeaHullAccumulation } from './emea-hull-accumulation.model';
import { EmeaHullAccumulationRepository } from './emea-hull-accumulation.repository';

export class EmeaHullAccumulationService {
  constructor(private readonly repo: EmeaHullAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaHullAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea hull accumulation approves so finance can reconcile. */
export function isEmeaHullAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reports on for the nightly close. */
export function isEmeaHullAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation allocates for the nightly close. */
export function isEmeaHullAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation allocates when the surveyor report arrives. */
export function isEmeaHullAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reverses for the claims handler queue. */
export function isEmeaHullAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation archives for the nightly close. */
export function isEmeaHullAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation loads after the broker amends the slip. */
export function isEmeaHullAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation enriches so finance can reconcile. */
export function isEmeaHullAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation re-rates so finance can reconcile. */
export function isEmeaHullAccumulationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation approves after the broker amends the slip. */
export function isEmeaHullAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation allocates ahead of the audit cut-off. */
export function isEmeaHullAccumulationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reverses when the vessel changes flag. */
export function isEmeaHullAccumulationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation screens for the nightly close. */
export function isEmeaHullAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation approves for the monthly bordereau. */
export function isEmeaHullAccumulationWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

