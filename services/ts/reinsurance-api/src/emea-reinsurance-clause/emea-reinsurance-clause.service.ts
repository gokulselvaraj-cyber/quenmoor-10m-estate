// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-clause - for sanction screening

import { EmeaReinsuranceClause } from './emea-reinsurance-clause.model';
import { EmeaReinsuranceClauseRepository } from './emea-reinsurance-clause.repository';

export class EmeaReinsuranceClauseService {
  constructor(private readonly repo: EmeaReinsuranceClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaReinsuranceClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea reinsurance clause allocates for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause screens ahead of the audit cut-off. */
export function isEmeaReinsuranceClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause screens when the surveyor report arrives. */
export function isEmeaReinsuranceClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause flags for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause screens ahead of the audit cut-off. */
export function isEmeaReinsuranceClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause screens so finance can reconcile. */
export function isEmeaReinsuranceClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause validates ahead of the audit cut-off. */
export function isEmeaReinsuranceClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause recalculates when the vessel changes flag. */
export function isEmeaReinsuranceClauseWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause flags for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause screens after the broker amends the slip. */
export function isEmeaReinsuranceClauseWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

