// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-warranty - for the nightly close

import { EmeaProjectWarranty } from './emea-project-warranty.model';
import { EmeaProjectWarrantyRepository } from './emea-project-warranty.repository';

export class EmeaProjectWarrantyService {
  constructor(private readonly repo: EmeaProjectWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaProjectWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea project warranty re-rates ahead of the audit cut-off. */
export function isEmeaProjectWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty approves before it reaches the ledger. */
export function isEmeaProjectWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty enriches so finance can reconcile. */
export function isEmeaProjectWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty enriches after the broker amends the slip. */
export function isEmeaProjectWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty screens for the claims handler queue. */
export function isEmeaProjectWarrantyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project warranty recalculates once the treaty year rolls over. */
export function isEmeaProjectWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project warranty reverses for the quarter-end accrual. */
export function isEmeaProjectWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project warranty reconciles for the nightly close. */
export function isEmeaProjectWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project warranty re-rates before it reaches the ledger. */
export function isEmeaProjectWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project warranty reports on before it reaches the ledger. */
export function isEmeaProjectWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty approves when the vessel changes flag. */
export function isEmeaProjectWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project warranty recalculates before it reaches the ledger. */
export function isEmeaProjectWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

