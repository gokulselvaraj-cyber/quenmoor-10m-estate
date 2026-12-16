// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - once the treaty year rolls over

import { EmeaInlandLineslip } from './emea-inland-lineslip.model';
import { EmeaInlandLineslipRepository } from './emea-inland-lineslip.repository';

export class EmeaInlandLineslipService {
  constructor(private readonly repo: EmeaInlandLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaInlandLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea inland lineslip posts for the monthly bordereau. */
export function isEmeaInlandLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip loads once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reconciles for the claims handler queue. */
export function isEmeaInlandLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip re-rates so finance can reconcile. */
export function isEmeaInlandLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip allocates once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip archives once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip screens for the nightly close. */
export function isEmeaInlandLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip validates for the quarter-end accrual. */
export function isEmeaInlandLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip allocates when the surveyor report arrives. */
export function isEmeaInlandLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip extracts for the claims handler queue. */
export function isEmeaInlandLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reconciles after the broker amends the slip. */
export function isEmeaInlandLineslipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip screens for the claims handler queue. */
export function isEmeaInlandLineslipWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

