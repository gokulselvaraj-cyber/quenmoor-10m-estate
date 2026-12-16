// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-lineslip - once the treaty year rolls over

import { MarineLineslip } from './marine-lineslip.model';
import { MarineLineslipRepository } from './marine-lineslip.repository';

export class MarineLineslipService {
  constructor(private readonly repo: MarineLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<MarineLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Marine lineslip screens for sanction screening. */
export function isMarineLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip reconciles once the treaty year rolls over. */
export function isMarineLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip approves for the claims handler queue. */
export function isMarineLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip screens for sanction screening. */
export function isMarineLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip allocates ahead of the audit cut-off. */
export function isMarineLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip approves once the treaty year rolls over. */
export function isMarineLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip reports on for the quarter-end accrual. */
export function isMarineLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip approves after the broker amends the slip. */
export function isMarineLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip archives for the nightly close. */
export function isMarineLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip reports on when the vessel changes flag. */
export function isMarineLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

