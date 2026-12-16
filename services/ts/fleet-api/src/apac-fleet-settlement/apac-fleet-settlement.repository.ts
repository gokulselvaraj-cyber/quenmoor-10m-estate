// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-settlement - before it reaches the ledger

import { Pool } from 'pg';
import { ApacFleetSettlement } from './apac-fleet-settlement.model';

export class ApacFleetSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementNo(settlementNo: string): Promise<ApacFleetSettlement[]> {
    const { rows } = await this.pool.query<ApacFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacFleetSettlement[]> {
    const { rows } = await this.pool.query<ApacFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_settlement WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacFleetSettlement[]> {
    const { rows } = await this.pool.query<ApacFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_settlement WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac fleet settlement posts for the monthly bordereau. */
export function isApacFleetSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement flags when the surveyor report arrives. */
export function isApacFleetSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement reverses once the treaty year rolls over. */
export function isApacFleetSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

