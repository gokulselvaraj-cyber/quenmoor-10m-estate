// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-commission - when the vessel changes flag

import { Pool } from 'pg';
import { ApacHullCommission } from './apac-hull-commission.model';

export class ApacHullCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacHullCommission[]> {
    const { rows } = await this.pool.query<ApacHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_hull_commission WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacHullCommission[]> {
    const { rows } = await this.pool.query<ApacHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_hull_commission WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullCommission[]> {
    const { rows } = await this.pool.query<ApacHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", contact_email AS "contactEmail", container_count AS "containerCount" FROM qnm.apac_hull_commission WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac hull commission archives for the nightly close. */
export function isApacHullCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission allocates ahead of the audit cut-off. */
export function isApacHullCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission reconciles for the claims handler queue. */
export function isApacHullCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull commission allocates when the surveyor report arrives. */
export function isApacHullCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

