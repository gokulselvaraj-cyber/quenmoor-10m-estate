// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-tariff - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacHullTariff } from './apac-hull-tariff.model';

export class ApacHullTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<ApacHullTariff[]> {
    const { rows } = await this.pool.query<ApacHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_hull_tariff WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacHullTariff[]> {
    const { rows } = await this.pool.query<ApacHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_hull_tariff WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacHullTariff[]> {
    const { rows } = await this.pool.query<ApacHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_hull_tariff WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac hull tariff loads before it reaches the ledger. */
export function isApacHullTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

