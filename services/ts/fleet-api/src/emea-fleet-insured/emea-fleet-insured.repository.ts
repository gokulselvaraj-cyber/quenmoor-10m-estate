// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-insured - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaFleetInsured } from './emea-fleet-insured.model';

export class EmeaFleetInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaFleetInsured[]> {
    const { rows } = await this.pool.query<EmeaFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", status_code AS "statusCode" FROM qnm.emea_fleet_insured WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaFleetInsured[]> {
    const { rows } = await this.pool.query<EmeaFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", status_code AS "statusCode" FROM qnm.emea_fleet_insured WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaFleetInsured[]> {
    const { rows } = await this.pool.query<EmeaFleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", status_code AS "statusCode" FROM qnm.emea_fleet_insured WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea fleet insured reports on for the monthly bordereau. */
export function isEmeaFleetInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured allocates when the surveyor report arrives. */
export function isEmeaFleetInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

