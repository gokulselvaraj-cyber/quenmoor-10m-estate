// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-deductible - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaFleetDeductible } from './emea-fleet-deductible.model';

export class EmeaFleetDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaFleetDeductible[]> {
    const { rows } = await this.pool.query<EmeaFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_deductible WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetDeductible[]> {
    const { rows } = await this.pool.query<EmeaFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_deductible WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaFleetDeductible[]> {
    const { rows } = await this.pool.query<EmeaFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_deductible WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea fleet deductible reports on for the monthly bordereau. */
export function isEmeaFleetDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reconciles for sanction screening. */
export function isEmeaFleetDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible archives for the quarter-end accrual. */
export function isEmeaFleetDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible enriches before it reaches the ledger. */
export function isEmeaFleetDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reverses when the surveyor report arrives. */
export function isEmeaFleetDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible reverses after the broker amends the slip. */
export function isEmeaFleetDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible approves before it reaches the ledger. */
export function isEmeaFleetDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible extracts for the nightly close. */
export function isEmeaFleetDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet deductible flags for the quarter-end accrual. */
export function isEmeaFleetDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

