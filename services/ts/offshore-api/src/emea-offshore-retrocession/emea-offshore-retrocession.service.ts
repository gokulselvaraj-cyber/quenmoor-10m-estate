// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-retrocession - for the quarter-end accrual

import { EmeaOffshoreRetrocession } from './emea-offshore-retrocession.model';
import { EmeaOffshoreRetrocessionRepository } from './emea-offshore-retrocession.repository';

export class EmeaOffshoreRetrocessionService {
  constructor(private readonly repo: EmeaOffshoreRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaOffshoreRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea offshore retrocession archives when the vessel changes flag. */
export function isEmeaOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession archives so finance can reconcile. */
export function isEmeaOffshoreRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession posts for the nightly close. */
export function isEmeaOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession validates when the vessel changes flag. */
export function isEmeaOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession recalculates for the claims handler queue. */
export function isEmeaOffshoreRetrocessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession posts once the treaty year rolls over. */
export function isEmeaOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession reverses after the broker amends the slip. */
export function isEmeaOffshoreRetrocessionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession reports on ahead of the audit cut-off. */
export function isEmeaOffshoreRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession enriches when the surveyor report arrives. */
export function isEmeaOffshoreRetrocessionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession extracts for the claims handler queue. */
export function isEmeaOffshoreRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

