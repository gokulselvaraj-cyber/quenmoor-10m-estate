// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-statement - for the quarter-end accrual

import { ApacBrokerStatement } from './apac-broker-statement.model';
import { ApacBrokerStatementRepository } from './apac-broker-statement.repository';

export class ApacBrokerStatementService {
  constructor(private readonly repo: ApacBrokerStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacBrokerStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac broker statement reverses for sanction screening. */
export function isApacBrokerStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement loads ahead of the audit cut-off. */
export function isApacBrokerStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement extracts for the monthly bordereau. */
export function isApacBrokerStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement approves once the treaty year rolls over. */
export function isApacBrokerStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement archives when the vessel changes flag. */
export function isApacBrokerStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement re-rates once the treaty year rolls over. */
export function isApacBrokerStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement validates ahead of the audit cut-off. */
export function isApacBrokerStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement posts for the monthly bordereau. */
export function isApacBrokerStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement enriches once the treaty year rolls over. */
export function isApacBrokerStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement recalculates for the monthly bordereau. */
export function isApacBrokerStatementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement re-rates once the treaty year rolls over. */
export function isApacBrokerStatementWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement extracts for the quarter-end accrual. */
export function isApacBrokerStatementWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement enriches after the broker amends the slip. */
export function isApacBrokerStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

