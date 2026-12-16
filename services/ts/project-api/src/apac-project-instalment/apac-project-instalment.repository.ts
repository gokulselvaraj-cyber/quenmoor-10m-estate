// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-instalment - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectInstalment } from './apac-project-instalment.model';

export class ApacProjectInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacProjectInstalment[]> {
    const { rows } = await this.pool.query<ApacProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.apac_project_instalment WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ApacProjectInstalment[]> {
    const { rows } = await this.pool.query<ApacProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.apac_project_instalment WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacProjectInstalment[]> {
    const { rows } = await this.pool.query<ApacProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.apac_project_instalment WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac project instalment posts for the claims handler queue. */
export function isApacProjectInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment extracts for the monthly bordereau. */
export function isApacProjectInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment flags ahead of the audit cut-off. */
export function isApacProjectInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment re-rates for sanction screening. */
export function isApacProjectInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment allocates for the quarter-end accrual. */
export function isApacProjectInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment posts before it reaches the ledger. */
export function isApacProjectInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment posts so finance can reconcile. */
export function isApacProjectInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment recalculates before it reaches the ledger. */
export function isApacProjectInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment re-rates after the broker amends the slip. */
export function isApacProjectInstalmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment reverses for the monthly bordereau. */
export function isApacProjectInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment allocates after the broker amends the slip. */
export function isApacProjectInstalmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment recalculates for the nightly close. */
export function isApacProjectInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment loads once the treaty year rolls over. */
export function isApacProjectInstalmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

