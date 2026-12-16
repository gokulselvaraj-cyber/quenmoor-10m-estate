// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-accumulation - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreAccumulation } from './offshore-accumulation.model';

export class OffshoreAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<OffshoreAccumulation[]> {
    const { rows } = await this.pool.query<OffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.offshore_accumulation WHERE accumulation_no = $1 ORDER BY offshore_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<OffshoreAccumulation[]> {
    const { rows } = await this.pool.query<OffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.offshore_accumulation WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<OffshoreAccumulation[]> {
    const { rows } = await this.pool.query<OffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.offshore_accumulation WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Offshore accumulation flags when the surveyor report arrives. */
export function isOffshoreAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reverses so finance can reconcile. */
export function isOffshoreAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reconciles for the quarter-end accrual. */
export function isOffshoreAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reconciles for the monthly bordereau. */
export function isOffshoreAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reconciles once the treaty year rolls over. */
export function isOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation validates before it reaches the ledger. */
export function isOffshoreAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore accumulation posts when the surveyor report arrives. */
export function isOffshoreAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation allocates so finance can reconcile. */
export function isOffshoreAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

