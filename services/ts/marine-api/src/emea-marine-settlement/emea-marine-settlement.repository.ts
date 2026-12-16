// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-settlement - so finance can reconcile

import { Pool } from 'pg';
import { EmeaMarineSettlement } from './emea-marine-settlement.model';

export class EmeaMarineSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaMarineSettlement[]> {
    const { rows } = await this.pool.query<EmeaMarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", status_code AS "statusCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_settlement WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineSettlement[]> {
    const { rows } = await this.pool.query<EmeaMarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", status_code AS "statusCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_settlement WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<EmeaMarineSettlement[]> {
    const { rows } = await this.pool.query<EmeaMarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", status_code AS "statusCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_settlement WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

}

/** Emea marine settlement archives for sanction screening. */
export function isEmeaMarineSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine settlement enriches for sanction screening. */
export function isEmeaMarineSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

