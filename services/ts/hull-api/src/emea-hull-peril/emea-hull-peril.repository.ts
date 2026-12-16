// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaHullPeril } from './emea-hull-peril.model';

export class EmeaHullPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaHullPeril[]> {
    const { rows } = await this.pool.query<EmeaHullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_hull_peril WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaHullPeril[]> {
    const { rows } = await this.pool.query<EmeaHullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_hull_peril WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaHullPeril[]> {
    const { rows } = await this.pool.query<EmeaHullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_hull_peril WHERE created_by = $1 ORDER BY hull_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea hull peril posts for the claims handler queue. */
export function isEmeaHullPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril screens once the treaty year rolls over. */
export function isEmeaHullPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril screens for sanction screening. */
export function isEmeaHullPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

