// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { EmeaInlandAdjuster } from './emea-inland-adjuster.model';

export class EmeaInlandAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaInlandAdjuster[]> {
    const { rows } = await this.pool.query<EmeaInlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.emea_inland_adjuster WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaInlandAdjuster[]> {
    const { rows } = await this.pool.query<EmeaInlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.emea_inland_adjuster WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandAdjuster[]> {
    const { rows } = await this.pool.query<EmeaInlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.emea_inland_adjuster WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea inland adjuster archives before it reaches the ledger. */
export function isEmeaInlandAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster screens for the monthly bordereau. */
export function isEmeaInlandAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster validates ahead of the audit cut-off. */
export function isEmeaInlandAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster archives once the treaty year rolls over. */
export function isEmeaInlandAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster recalculates for sanction screening. */
export function isEmeaInlandAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reverses when the vessel changes flag. */
export function isEmeaInlandAdjusterWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster re-rates ahead of the audit cut-off. */
export function isEmeaInlandAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

