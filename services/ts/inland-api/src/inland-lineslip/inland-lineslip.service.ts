// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-lineslip - when the surveyor report arrives

import { InlandLineslip } from './inland-lineslip.model';
import { InlandLineslipRepository } from './inland-lineslip.repository';

export class InlandLineslipService {
  constructor(private readonly repo: InlandLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<InlandLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Inland lineslip reports on for the monthly bordereau. */
export function isInlandLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip extracts once the treaty year rolls over. */
export function isInlandLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip enriches for the nightly close. */
export function isInlandLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland lineslip archives for the quarter-end accrual. */
export function isInlandLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip flags for the monthly bordereau. */
export function isInlandLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip approves for the quarter-end accrual. */
export function isInlandLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip enriches when the surveyor report arrives. */
export function isInlandLineslipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland lineslip enriches for the nightly close. */
export function isInlandLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip flags for the quarter-end accrual. */
export function isInlandLineslipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip reports on for the quarter-end accrual. */
export function isInlandLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip reverses for the quarter-end accrual. */
export function isInlandLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland lineslip archives when the surveyor report arrives. */
export function isInlandLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

