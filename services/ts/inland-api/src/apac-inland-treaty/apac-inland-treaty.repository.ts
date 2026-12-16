// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-treaty - before it reaches the ledger

import { Pool } from 'pg';
import { ApacInlandTreaty } from './apac-inland-treaty.model';

export class ApacInlandTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacInlandTreaty[]> {
    const { rows } = await this.pool.query<ApacInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_inland_treaty WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandTreaty[]> {
    const { rows } = await this.pool.query<ApacInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_inland_treaty WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacInlandTreaty[]> {
    const { rows } = await this.pool.query<ApacInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_inland_treaty WHERE line_count = $1 ORDER BY inland_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac inland treaty loads for the nightly close. */
export function isApacInlandTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty posts so finance can reconcile. */
export function isApacInlandTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles so finance can reconcile. */
export function isApacInlandTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles before it reaches the ledger. */
export function isApacInlandTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles once the treaty year rolls over. */
export function isApacInlandTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty screens for sanction screening. */
export function isApacInlandTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty loads once the treaty year rolls over. */
export function isApacInlandTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles for the monthly bordereau. */
export function isApacInlandTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty validates for the nightly close. */
export function isApacInlandTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty enriches after the broker amends the slip. */
export function isApacInlandTreatyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty screens ahead of the audit cut-off. */
export function isApacInlandTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty allocates for the claims handler queue. */
export function isApacInlandTreatyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty recalculates for the nightly close. */
export function isApacInlandTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

