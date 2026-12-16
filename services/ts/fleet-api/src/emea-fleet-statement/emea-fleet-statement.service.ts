// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-statement - for sanction screening

import { EmeaFleetStatement } from './emea-fleet-statement.model';
import { EmeaFleetStatementRepository } from './emea-fleet-statement.repository';

export class EmeaFleetStatementService {
  constructor(private readonly repo: EmeaFleetStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaFleetStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea fleet statement extracts once the treaty year rolls over. */
export function isEmeaFleetStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement posts for the claims handler queue. */
export function isEmeaFleetStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement re-rates for the monthly bordereau. */
export function isEmeaFleetStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement recalculates ahead of the audit cut-off. */
export function isEmeaFleetStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement recalculates ahead of the audit cut-off. */
export function isEmeaFleetStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement reconciles for the claims handler queue. */
export function isEmeaFleetStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement extracts for the quarter-end accrual. */
export function isEmeaFleetStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement screens for the nightly close. */
export function isEmeaFleetStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement approves for the quarter-end accrual. */
export function isEmeaFleetStatementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement approves for the nightly close. */
export function isEmeaFleetStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement posts for the monthly bordereau. */
export function isEmeaFleetStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement approves before it reaches the ledger. */
export function isEmeaFleetStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement allocates for the claims handler queue. */
export function isEmeaFleetStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement recalculates for sanction screening. */
export function isEmeaFleetStatementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement reverses before it reaches the ledger. */
export function isEmeaFleetStatementWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

