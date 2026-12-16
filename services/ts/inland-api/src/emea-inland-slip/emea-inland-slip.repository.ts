// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-slip - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandSlip } from './emea-inland-slip.model';

export class EmeaInlandSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandSlip[]> {
    const { rows } = await this.pool.query<EmeaInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", gross_amount AS "grossAmount" FROM qnm.emea_inland_slip WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaInlandSlip[]> {
    const { rows } = await this.pool.query<EmeaInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", gross_amount AS "grossAmount" FROM qnm.emea_inland_slip WHERE container_count = $1 ORDER BY inland_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaInlandSlip[]> {
    const { rows } = await this.pool.query<EmeaInlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", gross_amount AS "grossAmount" FROM qnm.emea_inland_slip WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea inland slip archives for the quarter-end accrual. */
export function isEmeaInlandSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland slip reports on so finance can reconcile. */
export function isEmeaInlandSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

