// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-accumulation - for the quarter-end accrual

import { EmeaReinsuranceAccumulation } from './emea-reinsurance-accumulation.model';
import { EmeaReinsuranceAccumulationRepository } from './emea-reinsurance-accumulation.repository';

export class EmeaReinsuranceAccumulationService {
  constructor(private readonly repo: EmeaReinsuranceAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaReinsuranceAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea reinsurance accumulation reports on so finance can reconcile. */
export function isEmeaReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation flags when the vessel changes flag. */
export function isEmeaReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation screens ahead of the audit cut-off. */
export function isEmeaReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation loads for the claims handler queue. */
export function isEmeaReinsuranceAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation validates for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation enriches for the monthly bordereau. */
export function isEmeaReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation extracts once the treaty year rolls over. */
export function isEmeaReinsuranceAccumulationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation loads so finance can reconcile. */
export function isEmeaReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation enriches for the nightly close. */
export function isEmeaReinsuranceAccumulationWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reports on for the monthly bordereau. */
export function isEmeaReinsuranceAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation flags for sanction screening. */
export function isEmeaReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

