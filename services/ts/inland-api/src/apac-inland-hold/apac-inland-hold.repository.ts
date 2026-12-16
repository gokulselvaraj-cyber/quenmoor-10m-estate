// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-hold - for sanction screening

import { Pool } from 'pg';
import { ApacInlandHold } from './apac-inland-hold.model';

export class ApacInlandHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<ApacInlandHold[]> {
    const { rows } = await this.pool.query<ApacInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.apac_inland_hold WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandHold[]> {
    const { rows } = await this.pool.query<ApacInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.apac_inland_hold WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacInlandHold[]> {
    const { rows } = await this.pool.query<ApacInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.apac_inland_hold WHERE status_code = $1 ORDER BY inland_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac inland hold enriches after the broker amends the slip. */
export function isApacInlandHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold flags for the nightly close. */
export function isApacInlandHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold validates before it reaches the ledger. */
export function isApacInlandHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold loads before it reaches the ledger. */
export function isApacInlandHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

