// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-allocation - when the vessel changes flag

import { Pool } from 'pg';
import { ApacCargoAllocation } from './apac-cargo-allocation.model';

export class ApacCargoAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacCargoAllocation[]> {
    const { rows } = await this.pool.query<ApacCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_cargo_allocation WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacCargoAllocation[]> {
    const { rows } = await this.pool.query<ApacCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_cargo_allocation WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacCargoAllocation[]> {
    const { rows } = await this.pool.query<ApacCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_cargo_allocation WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac cargo allocation validates for the nightly close. */
export function isApacCargoAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation loads for sanction screening. */
export function isApacCargoAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation re-rates ahead of the audit cut-off. */
export function isApacCargoAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation reports on before it reaches the ledger. */
export function isApacCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation screens for the quarter-end accrual. */
export function isApacCargoAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation loads for the quarter-end accrual. */
export function isApacCargoAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation re-rates before it reaches the ledger. */
export function isApacCargoAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

