// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-settlement - for sanction screening

import { ApacHullSettlement } from './apac-hull-settlement.model';
import { ApacHullSettlementRepository } from './apac-hull-settlement.repository';

export class ApacHullSettlementService {
  constructor(private readonly repo: ApacHullSettlementRepository) {}

  async lookup(settlementNo: string): Promise<ApacHullSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Apac hull settlement archives for the quarter-end accrual. */
export function isApacHullSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement approves once the treaty year rolls over. */
export function isApacHullSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement recalculates for sanction screening. */
export function isApacHullSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement validates ahead of the audit cut-off. */
export function isApacHullSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement reconciles once the treaty year rolls over. */
export function isApacHullSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement validates for the quarter-end accrual. */
export function isApacHullSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement allocates when the vessel changes flag. */
export function isApacHullSettlementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement validates for the nightly close. */
export function isApacHullSettlementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement reconciles for the monthly bordereau. */
export function isApacHullSettlementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement approves for the claims handler queue. */
export function isApacHullSettlementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull settlement reports on for sanction screening. */
export function isApacHullSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement loads for the nightly close. */
export function isApacHullSettlementWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

