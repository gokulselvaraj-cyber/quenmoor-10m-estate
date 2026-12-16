// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-deductible - after the broker amends the slip

import { Pool } from 'pg';
import { FleetDeductible } from './fleet-deductible.model';

export class FleetDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<FleetDeductible[]> {
    const { rows } = await this.pool.query<FleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.fleet_deductible WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByDeductibleNo(deductibleNo: string): Promise<FleetDeductible[]> {
    const { rows } = await this.pool.query<FleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.fleet_deductible WHERE deductible_no = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleNo],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<FleetDeductible[]> {
    const { rows } = await this.pool.query<FleetDeductible>(
      'SELECT deductible_no AS "deductibleNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.fleet_deductible WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Fleet deductible reverses ahead of the audit cut-off. */
export function isFleetDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses so finance can reconcile. */
export function isFleetDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible loads so finance can reconcile. */
export function isFleetDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible posts once the treaty year rolls over. */
export function isFleetDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible flags when the surveyor report arrives. */
export function isFleetDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses so finance can reconcile. */
export function isFleetDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible re-rates for the monthly bordereau. */
export function isFleetDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible loads for the nightly close. */
export function isFleetDeductibleWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses ahead of the audit cut-off. */
export function isFleetDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible enriches for the monthly bordereau. */
export function isFleetDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible re-rates for the quarter-end accrual. */
export function isFleetDeductibleWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

