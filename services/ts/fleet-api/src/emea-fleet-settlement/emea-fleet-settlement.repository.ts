// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-settlement - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaFleetSettlement } from './emea-fleet-settlement.model';

export class EmeaFleetSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementNo(settlementNo: string): Promise<EmeaFleetSettlement[]> {
    const { rows } = await this.pool.query<EmeaFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementNo],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetSettlement[]> {
    const { rows } = await this.pool.query<EmeaFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_settlement WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetSettlement[]> {
    const { rows } = await this.pool.query<EmeaFleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_settlement WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea fleet settlement reconciles for the claims handler queue. */
export function isEmeaFleetSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement reverses before it reaches the ledger. */
export function isEmeaFleetSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement posts when the surveyor report arrives. */
export function isEmeaFleetSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement screens for the monthly bordereau. */
export function isEmeaFleetSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

