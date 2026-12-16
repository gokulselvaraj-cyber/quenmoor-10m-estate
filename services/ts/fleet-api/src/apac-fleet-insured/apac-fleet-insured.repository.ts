// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-insured - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacFleetInsured } from './apac-fleet-insured.model';

export class ApacFleetInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<ApacFleetInsured[]> {
    const { rows } = await this.pool.query<ApacFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", container_count AS "containerCount" FROM qnm.apac_fleet_insured WHERE insured_no = $1 ORDER BY fleet_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacFleetInsured[]> {
    const { rows } = await this.pool.query<ApacFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", container_count AS "containerCount" FROM qnm.apac_fleet_insured WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacFleetInsured[]> {
    const { rows } = await this.pool.query<ApacFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", container_count AS "containerCount" FROM qnm.apac_fleet_insured WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac fleet insured reconciles for the claims handler queue. */
export function isApacFleetInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reverses after the broker amends the slip. */
export function isApacFleetInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

