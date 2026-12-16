// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-depot - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoDepot } from './apac-cargo-depot.model';

export class ApacCargoDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacCargoDepot[]> {
    const { rows } = await this.pool.query<ApacCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_cargo_depot WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByDepotNo(depotNo: string): Promise<ApacCargoDepot[]> {
    const { rows } = await this.pool.query<ApacCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_cargo_depot WHERE depot_no = $1 ORDER BY cargo_ref LIMIT 500',
      [depotNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacCargoDepot[]> {
    const { rows } = await this.pool.query<ApacCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", quantity AS "quantity", effective_date AS "effectiveDate" FROM qnm.apac_cargo_depot WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Apac cargo depot flags for the quarter-end accrual. */
export function isApacCargoDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot reconciles for the claims handler queue. */
export function isApacCargoDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo depot screens for the claims handler queue. */
export function isApacCargoDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo depot archives for the monthly bordereau. */
export function isApacCargoDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot approves once the treaty year rolls over. */
export function isApacCargoDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

