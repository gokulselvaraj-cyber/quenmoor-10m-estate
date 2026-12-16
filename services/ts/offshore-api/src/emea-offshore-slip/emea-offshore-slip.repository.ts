// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-slip - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaOffshoreSlip } from './emea-offshore-slip.model';

export class EmeaOffshoreSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaOffshoreSlip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_offshore_slip WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findBySlipNo(slipNo: string): Promise<EmeaOffshoreSlip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_offshore_slip WHERE slip_no = $1 ORDER BY offshore_ref LIMIT 100',
      [slipNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaOffshoreSlip[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_offshore_slip WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea offshore slip flags for the monthly bordereau. */
export function isEmeaOffshoreSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip archives for the claims handler queue. */
export function isEmeaOffshoreSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip enriches for sanction screening. */
export function isEmeaOffshoreSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip validates so finance can reconcile. */
export function isEmeaOffshoreSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

