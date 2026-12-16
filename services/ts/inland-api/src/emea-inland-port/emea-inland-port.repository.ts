// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-port - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaInlandPort } from './emea-inland-port.model';

export class EmeaInlandPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortNo(portNo: string): Promise<EmeaInlandPort[]> {
    const { rows } = await this.pool.query<EmeaInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_inland_port WHERE port_no = $1 ORDER BY inland_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaInlandPort[]> {
    const { rows } = await this.pool.query<EmeaInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_inland_port WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaInlandPort[]> {
    const { rows } = await this.pool.query<EmeaInlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_inland_port WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea inland port reverses once the treaty year rolls over. */
export function isEmeaInlandPortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland port screens for the quarter-end accrual. */
export function isEmeaInlandPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

