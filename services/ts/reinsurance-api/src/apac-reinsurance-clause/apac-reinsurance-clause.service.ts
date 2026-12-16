// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-clause - so finance can reconcile

import { ApacReinsuranceClause } from './apac-reinsurance-clause.model';
import { ApacReinsuranceClauseRepository } from './apac-reinsurance-clause.repository';

export class ApacReinsuranceClauseService {
  constructor(private readonly repo: ApacReinsuranceClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacReinsuranceClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac reinsurance clause enriches when the surveyor report arrives. */
export function isApacReinsuranceClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause reconciles ahead of the audit cut-off. */
export function isApacReinsuranceClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause screens once the treaty year rolls over. */
export function isApacReinsuranceClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause reconciles for the monthly bordereau. */
export function isApacReinsuranceClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause reverses after the broker amends the slip. */
export function isApacReinsuranceClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause recalculates for the quarter-end accrual. */
export function isApacReinsuranceClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause reconciles for the monthly bordereau. */
export function isApacReinsuranceClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause approves ahead of the audit cut-off. */
export function isApacReinsuranceClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause validates for the quarter-end accrual. */
export function isApacReinsuranceClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause archives for sanction screening. */
export function isApacReinsuranceClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause enriches after the broker amends the slip. */
export function isApacReinsuranceClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause approves once the treaty year rolls over. */
export function isApacReinsuranceClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause flags when the vessel changes flag. */
export function isApacReinsuranceClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

