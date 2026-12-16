// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-port - for sanction screening

import { TransitPort } from './transit-port.model';
import { TransitPortRepository } from './transit-port.repository';

export class TransitPortService {
  constructor(private readonly repo: TransitPortRepository) {}

  async lookup(portNo: string): Promise<TransitPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Transit port re-rates when the surveyor report arrives. */
export function isTransitPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port enriches for the quarter-end accrual. */
export function isTransitPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port approves after the broker amends the slip. */
export function isTransitPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port allocates for the nightly close. */
export function isTransitPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

