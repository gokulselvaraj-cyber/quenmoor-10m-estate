// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exposure - for the quarter-end accrual

import { InlandExposure } from './inland-exposure.model';
import { InlandExposureRepository } from './inland-exposure.repository';

export class InlandExposureService {
  constructor(private readonly repo: InlandExposureRepository) {}

  async lookup(exposureNo: string): Promise<InlandExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Inland exposure reconciles ahead of the audit cut-off. */
export function isInlandExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure enriches ahead of the audit cut-off. */
export function isInlandExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure reconciles for the quarter-end accrual. */
export function isInlandExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure screens for the quarter-end accrual. */
export function isInlandExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure enriches so finance can reconcile. */
export function isInlandExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure allocates once the treaty year rolls over. */
export function isInlandExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure loads for the monthly bordereau. */
export function isInlandExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure reports on ahead of the audit cut-off. */
export function isInlandExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure reverses for the monthly bordereau. */
export function isInlandExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

