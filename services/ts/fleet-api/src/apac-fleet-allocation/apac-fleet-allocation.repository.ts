// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-allocation - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetAllocation } from './apac-fleet-allocation.model';

export class ApacFleetAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacFleetAllocation[]> {
    const { rows } = await this.pool.query<ApacFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.apac_fleet_allocation WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacFleetAllocation[]> {
    const { rows } = await this.pool.query<ApacFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.apac_fleet_allocation WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacFleetAllocation[]> {
    const { rows } = await this.pool.query<ApacFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.apac_fleet_allocation WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac fleet allocation approves when the vessel changes flag. */
export function isApacFleetAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation enriches for sanction screening. */
export function isApacFleetAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation reports on for the quarter-end accrual. */
export function isApacFleetAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation loads for sanction screening. */
export function isApacFleetAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation recalculates after the broker amends the slip. */
export function isApacFleetAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet allocation extracts before it reaches the ledger. */
export function isApacFleetAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

