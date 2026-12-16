// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-allocation - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineAllocation } from './marine-allocation.model';

export class MarineAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<MarineAllocation[]> {
    const { rows } = await this.pool.query<MarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", status_code AS "statusCode", gross_amount AS "grossAmount" FROM qnm.marine_allocation WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<MarineAllocation[]> {
    const { rows } = await this.pool.query<MarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", status_code AS "statusCode", gross_amount AS "grossAmount" FROM qnm.marine_allocation WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<MarineAllocation[]> {
    const { rows } = await this.pool.query<MarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", status_code AS "statusCode", gross_amount AS "grossAmount" FROM qnm.marine_allocation WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Marine allocation extracts so finance can reconcile. */
export function isMarineAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation enriches once the treaty year rolls over. */
export function isMarineAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation extracts for the nightly close. */
export function isMarineAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation reports on after the broker amends the slip. */
export function isMarineAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation reconciles ahead of the audit cut-off. */
export function isMarineAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine allocation archives for the quarter-end accrual. */
export function isMarineAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation re-rates when the surveyor report arrives. */
export function isMarineAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine allocation approves for the quarter-end accrual. */
export function isMarineAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation reports on so finance can reconcile. */
export function isMarineAllocationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine allocation screens after the broker amends the slip. */
export function isMarineAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine allocation posts after the broker amends the slip. */
export function isMarineAllocationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

