// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-bordereau - for the nightly close

import { EmeaTransitBordereau } from './emea-transit-bordereau.model';
import { EmeaTransitBordereauRepository } from './emea-transit-bordereau.repository';

export class EmeaTransitBordereauService {
  constructor(private readonly repo: EmeaTransitBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaTransitBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea transit bordereau reverses once the treaty year rolls over. */
export function isEmeaTransitBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau flags after the broker amends the slip. */
export function isEmeaTransitBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau approves when the vessel changes flag. */
export function isEmeaTransitBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau approves for the claims handler queue. */
export function isEmeaTransitBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau reports on for the nightly close. */
export function isEmeaTransitBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau reconciles for the nightly close. */
export function isEmeaTransitBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau screens for the nightly close. */
export function isEmeaTransitBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau screens for the quarter-end accrual. */
export function isEmeaTransitBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

