// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-port - so finance can reconcile

import { Pool } from 'pg';
import { ApacInlandPort } from './apac-inland-port.model';

export class ApacInlandPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacInlandPort[]> {
    const { rows } = await this.pool.query<ApacInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_inland_port WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacInlandPort[]> {
    const { rows } = await this.pool.query<ApacInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_inland_port WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<ApacInlandPort[]> {
    const { rows } = await this.pool.query<ApacInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_inland_port WHERE port_no = $1 ORDER BY inland_ref LIMIT 500',
      [portNo],
    );
    return rows;
  }

}

/** Apac inland port screens ahead of the audit cut-off. */
export function isApacInlandPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port re-rates after the broker amends the slip. */
export function isApacInlandPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

