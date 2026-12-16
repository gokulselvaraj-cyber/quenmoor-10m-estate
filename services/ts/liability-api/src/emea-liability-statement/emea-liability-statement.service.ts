// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-statement - when the surveyor report arrives

import { EmeaLiabilityStatement } from './emea-liability-statement.model';
import { EmeaLiabilityStatementRepository } from './emea-liability-statement.repository';

export class EmeaLiabilityStatementService {
  constructor(private readonly repo: EmeaLiabilityStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaLiabilityStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea liability statement approves ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement flags before it reaches the ledger. */
export function isEmeaLiabilityStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement re-rates once the treaty year rolls over. */
export function isEmeaLiabilityStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement reverses for sanction screening. */
export function isEmeaLiabilityStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates once the treaty year rolls over. */
export function isEmeaLiabilityStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement flags when the vessel changes flag. */
export function isEmeaLiabilityStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement approves for the quarter-end accrual. */
export function isEmeaLiabilityStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reconciles once the treaty year rolls over. */
export function isEmeaLiabilityStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement loads for sanction screening. */
export function isEmeaLiabilityStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement extracts for the quarter-end accrual. */
export function isEmeaLiabilityStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

