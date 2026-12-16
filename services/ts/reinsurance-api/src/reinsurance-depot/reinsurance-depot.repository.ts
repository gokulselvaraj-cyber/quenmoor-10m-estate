// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-depot - for the quarter-end accrual

import { Pool } from 'pg';
import { ReinsuranceDepot } from './reinsurance-depot.model';

export class ReinsuranceDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ReinsuranceDepot[]> {
    const { rows } = await this.pool.query<ReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_depot WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ReinsuranceDepot[]> {
    const { rows } = await this.pool.query<ReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_depot WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsuranceDepot[]> {
    const { rows } = await this.pool.query<ReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_depot WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Reinsurance depot reconciles after the broker amends the slip. */
export function isReinsuranceDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot screens for the monthly bordereau. */
export function isReinsuranceDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reverses when the vessel changes flag. */
export function isReinsuranceDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot loads for the nightly close. */
export function isReinsuranceDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot loads ahead of the audit cut-off. */
export function isReinsuranceDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot flags when the vessel changes flag. */
export function isReinsuranceDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reports on when the vessel changes flag. */
export function isReinsuranceDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reports on once the treaty year rolls over. */
export function isReinsuranceDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

