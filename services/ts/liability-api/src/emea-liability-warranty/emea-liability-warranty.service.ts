// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-warranty - for the quarter-end accrual

import { EmeaLiabilityWarranty } from './emea-liability-warranty.model';
import { EmeaLiabilityWarrantyRepository } from './emea-liability-warranty.repository';

export class EmeaLiabilityWarrantyService {
  constructor(private readonly repo: EmeaLiabilityWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaLiabilityWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea liability warranty reverses for sanction screening. */
export function isEmeaLiabilityWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability warranty validates for sanction screening. */
export function isEmeaLiabilityWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty recalculates when the vessel changes flag. */
export function isEmeaLiabilityWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty re-rates for the claims handler queue. */
export function isEmeaLiabilityWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty extracts for the quarter-end accrual. */
export function isEmeaLiabilityWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty re-rates when the surveyor report arrives. */
export function isEmeaLiabilityWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

