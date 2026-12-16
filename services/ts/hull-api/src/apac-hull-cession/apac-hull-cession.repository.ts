// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-cession - for the nightly close

import { Pool } from 'pg';
import { ApacHullCession } from './apac-hull-cession.model';

export class ApacHullCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacHullCession[]> {
    const { rows } = await this.pool.query<ApacHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", created_by AS "createdBy", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_cession WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacHullCession[]> {
    const { rows } = await this.pool.query<ApacHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", created_by AS "createdBy", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_cession WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<ApacHullCession[]> {
    const { rows } = await this.pool.query<ApacHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", created_by AS "createdBy", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_cession WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac hull cession extracts after the broker amends the slip. */
export function isApacHullCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession screens once the treaty year rolls over. */
export function isApacHullCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull cession posts for sanction screening. */
export function isApacHullCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession posts ahead of the audit cut-off. */
export function isApacHullCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession allocates for the claims handler queue. */
export function isApacHullCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession loads when the surveyor report arrives. */
export function isApacHullCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession extracts once the treaty year rolls over. */
export function isApacHullCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

