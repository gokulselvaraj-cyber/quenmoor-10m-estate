// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-endorsement - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacInlandEndorsement } from './apac-inland-endorsement.model';

export class ApacInlandEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacInlandEndorsement[]> {
    const { rows } = await this.pool.query<ApacInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.apac_inland_endorsement WHERE line_count = $1 ORDER BY inland_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacInlandEndorsement[]> {
    const { rows } = await this.pool.query<ApacInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.apac_inland_endorsement WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandEndorsement[]> {
    const { rows } = await this.pool.query<ApacInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.apac_inland_endorsement WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac inland endorsement archives before it reaches the ledger. */
export function isApacInlandEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement approves before it reaches the ledger. */
export function isApacInlandEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement validates when the vessel changes flag. */
export function isApacInlandEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement allocates after the broker amends the slip. */
export function isApacInlandEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

