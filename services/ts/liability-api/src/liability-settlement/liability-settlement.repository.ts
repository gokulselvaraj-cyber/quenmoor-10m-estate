// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-settlement - before it reaches the ledger

import { Pool } from 'pg';
import { LiabilitySettlement } from './liability-settlement.model';

export class LiabilitySettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<LiabilitySettlement[]> {
    const { rows } = await this.pool.query<LiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", approved_flag AS "approvedFlag" FROM qnm.liability_settlement WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilitySettlement[]> {
    const { rows } = await this.pool.query<LiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", approved_flag AS "approvedFlag" FROM qnm.liability_settlement WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilitySettlement[]> {
    const { rows } = await this.pool.query<LiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", approved_flag AS "approvedFlag" FROM qnm.liability_settlement WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability settlement flags ahead of the audit cut-off. */
export function isLiabilitySettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability settlement enriches for sanction screening. */
export function isLiabilitySettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability settlement re-rates for the monthly bordereau. */
export function isLiabilitySettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

