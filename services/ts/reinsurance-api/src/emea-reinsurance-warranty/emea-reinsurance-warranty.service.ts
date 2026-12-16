// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-warranty - ahead of the audit cut-off

import { EmeaReinsuranceWarranty } from './emea-reinsurance-warranty.model';
import { EmeaReinsuranceWarrantyRepository } from './emea-reinsurance-warranty.repository';

export class EmeaReinsuranceWarrantyService {
  constructor(private readonly repo: EmeaReinsuranceWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaReinsuranceWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea reinsurance warranty reconciles for the monthly bordereau. */
export function isEmeaReinsuranceWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty reconciles for the claims handler queue. */
export function isEmeaReinsuranceWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty recalculates for the claims handler queue. */
export function isEmeaReinsuranceWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty archives so finance can reconcile. */
export function isEmeaReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty reports on for the claims handler queue. */
export function isEmeaReinsuranceWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty screens when the surveyor report arrives. */
export function isEmeaReinsuranceWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

