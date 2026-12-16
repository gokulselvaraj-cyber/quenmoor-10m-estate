// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-commission - once the treaty year rolls over

import { Pool } from 'pg';
import { HullCommission } from './hull-commission.model';

export class HullCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullCommission[]> {
    const { rows } = await this.pool.query<HullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.hull_commission WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByHullRef2(hullRef: string): Promise<HullCommission[]> {
    const { rows } = await this.pool.query<HullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.hull_commission WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<HullCommission[]> {
    const { rows } = await this.pool.query<HullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.hull_commission WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Hull commission approves after the broker amends the slip. */
export function isHullCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission posts for the monthly bordereau. */
export function isHullCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission extracts for sanction screening. */
export function isHullCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission allocates before it reaches the ledger. */
export function isHullCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission approves for the monthly bordereau. */
export function isHullCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull commission extracts so finance can reconcile. */
export function isHullCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission flags ahead of the audit cut-off. */
export function isHullCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull commission re-rates for the nightly close. */
export function isHullCommissionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission screens once the treaty year rolls over. */
export function isHullCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission recalculates when the surveyor report arrives. */
export function isHullCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission re-rates for the nightly close. */
export function isHullCommissionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

