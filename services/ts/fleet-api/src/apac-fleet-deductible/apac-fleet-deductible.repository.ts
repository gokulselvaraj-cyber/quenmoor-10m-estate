// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacFleetDeductible } from './apac-fleet-deductible.model';

export class ApacFleetDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleNo(deductibleNo: string): Promise<ApacFleetDeductible[]> {
    const { rows } = await this.pool.query<ApacFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", sum_insured AS "sumInsured" FROM qnm.apac_fleet_deductible WHERE deductible_no = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacFleetDeductible[]> {
    const { rows } = await this.pool.query<ApacFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", sum_insured AS "sumInsured" FROM qnm.apac_fleet_deductible WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacFleetDeductible[]> {
    const { rows } = await this.pool.query<ApacFleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", sum_insured AS "sumInsured" FROM qnm.apac_fleet_deductible WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac fleet deductible loads once the treaty year rolls over. */
export function isApacFleetDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible flags for sanction screening. */
export function isApacFleetDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible enriches when the vessel changes flag. */
export function isApacFleetDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible re-rates so finance can reconcile. */
export function isApacFleetDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible approves for the quarter-end accrual. */
export function isApacFleetDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible re-rates for the monthly bordereau. */
export function isApacFleetDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reverses for the monthly bordereau. */
export function isApacFleetDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reconciles when the surveyor report arrives. */
export function isApacFleetDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

