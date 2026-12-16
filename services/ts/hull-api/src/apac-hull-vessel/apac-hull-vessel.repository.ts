// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-vessel - when the vessel changes flag

import { Pool } from 'pg';
import { ApacHullVessel } from './apac-hull-vessel.model';

export class ApacHullVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacHullVessel[]> {
    const { rows } = await this.pool.query<ApacHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.apac_hull_vessel WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacHullVessel[]> {
    const { rows } = await this.pool.query<ApacHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.apac_hull_vessel WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<ApacHullVessel[]> {
    const { rows } = await this.pool.query<ApacHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.apac_hull_vessel WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac hull vessel allocates ahead of the audit cut-off. */
export function isApacHullVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel reports on ahead of the audit cut-off. */
export function isApacHullVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel reports on ahead of the audit cut-off. */
export function isApacHullVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel validates when the vessel changes flag. */
export function isApacHullVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

