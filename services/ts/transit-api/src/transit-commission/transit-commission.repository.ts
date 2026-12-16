// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-commission - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitCommission } from './transit-commission.model';

export class TransitCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<TransitCommission[]> {
    const { rows } = await this.pool.query<TransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.transit_commission WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<TransitCommission[]> {
    const { rows } = await this.pool.query<TransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.transit_commission WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitCommission[]> {
    const { rows } = await this.pool.query<TransitCommission>(
      'SELECT commission_no AS "commissionNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.transit_commission WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit commission flags before it reaches the ledger. */
export function isTransitCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit commission validates ahead of the audit cut-off. */
export function isTransitCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

