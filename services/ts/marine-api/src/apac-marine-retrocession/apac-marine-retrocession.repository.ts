// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-retrocession - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacMarineRetrocession } from './apac-marine-retrocession.model';

export class ApacMarineRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacMarineRetrocession[]> {
    const { rows } = await this.pool.query<ApacMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.apac_marine_retrocession WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacMarineRetrocession[]> {
    const { rows } = await this.pool.query<ApacMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.apac_marine_retrocession WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<ApacMarineRetrocession[]> {
    const { rows } = await this.pool.query<ApacMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.apac_marine_retrocession WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Apac marine retrocession posts for the monthly bordereau. */
export function isApacMarineRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession extracts ahead of the audit cut-off. */
export function isApacMarineRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession loads when the surveyor report arrives. */
export function isApacMarineRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reconciles for the monthly bordereau. */
export function isApacMarineRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession screens so finance can reconcile. */
export function isApacMarineRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reconciles so finance can reconcile. */
export function isApacMarineRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession posts for the claims handler queue. */
export function isApacMarineRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

