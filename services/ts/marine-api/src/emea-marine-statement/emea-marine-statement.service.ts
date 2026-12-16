// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-statement - for the nightly close

import { EmeaMarineStatement } from './emea-marine-statement.model';
import { EmeaMarineStatementRepository } from './emea-marine-statement.repository';

export class EmeaMarineStatementService {
  constructor(private readonly repo: EmeaMarineStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaMarineStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea marine statement reconciles so finance can reconcile. */
export function isEmeaMarineStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement reconciles when the vessel changes flag. */
export function isEmeaMarineStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement archives for the quarter-end accrual. */
export function isEmeaMarineStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement flags for the claims handler queue. */
export function isEmeaMarineStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement screens after the broker amends the slip. */
export function isEmeaMarineStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement re-rates for the quarter-end accrual. */
export function isEmeaMarineStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement reverses for sanction screening. */
export function isEmeaMarineStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement screens for the quarter-end accrual. */
export function isEmeaMarineStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement approves so finance can reconcile. */
export function isEmeaMarineStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement reverses for the quarter-end accrual. */
export function isEmeaMarineStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement loads when the vessel changes flag. */
export function isEmeaMarineStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement enriches before it reaches the ledger. */
export function isEmeaMarineStatementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

