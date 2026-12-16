// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-commission - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitCommission } from './emea-transit-commission.model';

export class EmeaTransitCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<EmeaTransitCommission[]> {
    const { rows } = await this.pool.query<EmeaTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", contact_email AS "contactEmail", updated_ts AS "updatedTs" FROM qnm.emea_transit_commission WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitCommission[]> {
    const { rows } = await this.pool.query<EmeaTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", contact_email AS "contactEmail", updated_ts AS "updatedTs" FROM qnm.emea_transit_commission WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitCommission[]> {
    const { rows } = await this.pool.query<EmeaTransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", contact_email AS "contactEmail", updated_ts AS "updatedTs" FROM qnm.emea_transit_commission WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea transit commission flags for the nightly close. */
export function isEmeaTransitCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission archives before it reaches the ledger. */
export function isEmeaTransitCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission reconciles for the monthly bordereau. */
export function isEmeaTransitCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission re-rates ahead of the audit cut-off. */
export function isEmeaTransitCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission allocates for the quarter-end accrual. */
export function isEmeaTransitCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

