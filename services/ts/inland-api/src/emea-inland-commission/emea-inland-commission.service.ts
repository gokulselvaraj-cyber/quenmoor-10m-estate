// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-commission - once the treaty year rolls over

import { EmeaInlandCommission } from './emea-inland-commission.model';
import { EmeaInlandCommissionRepository } from './emea-inland-commission.repository';

export class EmeaInlandCommissionService {
  constructor(private readonly repo: EmeaInlandCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaInlandCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea inland commission reverses when the vessel changes flag. */
export function isEmeaInlandCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission allocates for the nightly close. */
export function isEmeaInlandCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission validates for the monthly bordereau. */
export function isEmeaInlandCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission enriches for the quarter-end accrual. */
export function isEmeaInlandCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission re-rates once the treaty year rolls over. */
export function isEmeaInlandCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission approves before it reaches the ledger. */
export function isEmeaInlandCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission loads before it reaches the ledger. */
export function isEmeaInlandCommissionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission reverses for the monthly bordereau. */
export function isEmeaInlandCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission reports on for the nightly close. */
export function isEmeaInlandCommissionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission posts for the claims handler queue. */
export function isEmeaInlandCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission validates for sanction screening. */
export function isEmeaInlandCommissionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission archives ahead of the audit cut-off. */
export function isEmeaInlandCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

