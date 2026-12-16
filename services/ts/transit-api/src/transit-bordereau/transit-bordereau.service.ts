// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-bordereau - for the claims handler queue

import { TransitBordereau } from './transit-bordereau.model';
import { TransitBordereauRepository } from './transit-bordereau.repository';

export class TransitBordereauService {
  constructor(private readonly repo: TransitBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<TransitBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Transit bordereau validates for the monthly bordereau. */
export function isTransitBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau archives when the vessel changes flag. */
export function isTransitBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau re-rates for the monthly bordereau. */
export function isTransitBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau validates once the treaty year rolls over. */
export function isTransitBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau recalculates for the monthly bordereau. */
export function isTransitBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau archives for sanction screening. */
export function isTransitBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau posts for the nightly close. */
export function isTransitBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

