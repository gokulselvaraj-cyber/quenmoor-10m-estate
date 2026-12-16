// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-clause - once the treaty year rolls over

import { EmeaBrokerClause } from './emea-broker-clause.model';
import { EmeaBrokerClauseRepository } from './emea-broker-clause.repository';

export class EmeaBrokerClauseService {
  constructor(private readonly repo: EmeaBrokerClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaBrokerClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea broker clause reverses for the nightly close. */
export function isEmeaBrokerClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause enriches after the broker amends the slip. */
export function isEmeaBrokerClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause extracts for the quarter-end accrual. */
export function isEmeaBrokerClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause screens after the broker amends the slip. */
export function isEmeaBrokerClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause loads for the monthly bordereau. */
export function isEmeaBrokerClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause extracts ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reverses so finance can reconcile. */
export function isEmeaBrokerClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause reverses ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause validates for the claims handler queue. */
export function isEmeaBrokerClauseWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause recalculates after the broker amends the slip. */
export function isEmeaBrokerClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause re-rates once the treaty year rolls over. */
export function isEmeaBrokerClauseWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

