// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-depot - after the broker amends the slip

import { Pool } from 'pg';
import { InlandDepot } from './inland-depot.model';

export class InlandDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<InlandDepot[]> {
    const { rows } = await this.pool.query<InlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.inland_depot WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandDepot[]> {
    const { rows } = await this.pool.query<InlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.inland_depot WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<InlandDepot[]> {
    const { rows } = await this.pool.query<InlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.inland_depot WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Inland depot reverses for sanction screening. */
export function isInlandDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot allocates for the nightly close. */
export function isInlandDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot archives for the quarter-end accrual. */
export function isInlandDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot approves before it reaches the ledger. */
export function isInlandDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot posts ahead of the audit cut-off. */
export function isInlandDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland depot reports on so finance can reconcile. */
export function isInlandDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot reports on once the treaty year rolls over. */
export function isInlandDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

