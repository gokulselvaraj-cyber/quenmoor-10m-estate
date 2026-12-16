// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-retrocession - for the nightly close

import { MarineRetrocession } from './marine-retrocession.model';
import { MarineRetrocessionRepository } from './marine-retrocession.repository';

export class MarineRetrocessionService {
  constructor(private readonly repo: MarineRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<MarineRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Marine retrocession re-rates for the monthly bordereau. */
export function isMarineRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession screens when the vessel changes flag. */
export function isMarineRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession flags once the treaty year rolls over. */
export function isMarineRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession loads ahead of the audit cut-off. */
export function isMarineRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession reverses for the claims handler queue. */
export function isMarineRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession enriches for the nightly close. */
export function isMarineRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession screens ahead of the audit cut-off. */
export function isMarineRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

