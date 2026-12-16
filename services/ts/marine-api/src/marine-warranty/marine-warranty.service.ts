// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-warranty - for the monthly bordereau

import { MarineWarranty } from './marine-warranty.model';
import { MarineWarrantyRepository } from './marine-warranty.repository';

export class MarineWarrantyService {
  constructor(private readonly repo: MarineWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<MarineWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Marine warranty enriches for sanction screening. */
export function isMarineWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty enriches when the surveyor report arrives. */
export function isMarineWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty validates for the nightly close. */
export function isMarineWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty allocates for the monthly bordereau. */
export function isMarineWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty re-rates so finance can reconcile. */
export function isMarineWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine warranty enriches for sanction screening. */
export function isMarineWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

