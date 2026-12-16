// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-adjuster - after the broker amends the slip

import { EmeaBrokerAdjuster } from './emea-broker-adjuster.model';
import { EmeaBrokerAdjusterRepository } from './emea-broker-adjuster.repository';

export class EmeaBrokerAdjusterService {
  constructor(private readonly repo: EmeaBrokerAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaBrokerAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea broker adjuster reports on once the treaty year rolls over. */
export function isEmeaBrokerAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reverses for the nightly close. */
export function isEmeaBrokerAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster archives for sanction screening. */
export function isEmeaBrokerAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reconciles for the monthly bordereau. */
export function isEmeaBrokerAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reconciles so finance can reconcile. */
export function isEmeaBrokerAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster posts for the claims handler queue. */
export function isEmeaBrokerAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster approves for the claims handler queue. */
export function isEmeaBrokerAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

