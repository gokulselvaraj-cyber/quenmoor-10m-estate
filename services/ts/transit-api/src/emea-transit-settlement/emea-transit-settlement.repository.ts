// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-settlement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitSettlement } from './emea-transit-settlement.model';

export class EmeaTransitSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaTransitSettlement[]> {
    const { rows } = await this.pool.query<EmeaTransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_settlement WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaTransitSettlement[]> {
    const { rows } = await this.pool.query<EmeaTransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_settlement WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaTransitSettlement[]> {
    const { rows } = await this.pool.query<EmeaTransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_settlement WHERE container_count = $1 ORDER BY transit_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Emea transit settlement reconciles for the quarter-end accrual. */
export function isEmeaTransitSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement validates for the claims handler queue. */
export function isEmeaTransitSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement extracts once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags so finance can reconcile. */
export function isEmeaTransitSettlementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

