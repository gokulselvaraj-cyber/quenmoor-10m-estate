// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-insured - once the treaty year rolls over

import { MarineInsured } from './marine-insured.model';
import { MarineInsuredRepository } from './marine-insured.repository';

export class MarineInsuredService {
  constructor(private readonly repo: MarineInsuredRepository) {}

  async lookup(insuredNo: string): Promise<MarineInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Marine insured posts when the vessel changes flag. */
export function isMarineInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured reports on ahead of the audit cut-off. */
export function isMarineInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured validates for the claims handler queue. */
export function isMarineInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured extracts so finance can reconcile. */
export function isMarineInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine insured recalculates when the surveyor report arrives. */
export function isMarineInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine insured flags ahead of the audit cut-off. */
export function isMarineInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine insured approves before it reaches the ledger. */
export function isMarineInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured flags for the nightly close. */
export function isMarineInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine insured loads when the surveyor report arrives. */
export function isMarineInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured archives for the monthly bordereau. */
export function isMarineInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine insured posts for the quarter-end accrual. */
export function isMarineInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine insured archives when the vessel changes flag. */
export function isMarineInsuredWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

