// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-binder - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineBinder } from './apac-marine-binder.model';

export class ApacMarineBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacMarineBinder[]> {
    const { rows } = await this.pool.query<ApacMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", contact_email AS "contactEmail" FROM qnm.apac_marine_binder WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarineBinder[]> {
    const { rows } = await this.pool.query<ApacMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", contact_email AS "contactEmail" FROM qnm.apac_marine_binder WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacMarineBinder[]> {
    const { rows } = await this.pool.query<ApacMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", contact_email AS "contactEmail" FROM qnm.apac_marine_binder WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac marine binder reports on for the monthly bordereau. */
export function isApacMarineBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine binder reconciles before it reaches the ledger. */
export function isApacMarineBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine binder re-rates before it reaches the ledger. */
export function isApacMarineBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

