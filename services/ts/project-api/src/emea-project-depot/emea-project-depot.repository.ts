// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-depot - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaProjectDepot } from './emea-project-depot.model';

export class EmeaProjectDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectDepot[]> {
    const { rows } = await this.pool.query<EmeaProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", settlement_date AS "settlementDate", status_code AS "statusCode" FROM qnm.emea_project_depot WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectDepot[]> {
    const { rows } = await this.pool.query<EmeaProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", settlement_date AS "settlementDate", status_code AS "statusCode" FROM qnm.emea_project_depot WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaProjectDepot[]> {
    const { rows } = await this.pool.query<EmeaProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", settlement_date AS "settlementDate", status_code AS "statusCode" FROM qnm.emea_project_depot WHERE created_ts = $1 ORDER BY project_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea project depot reconciles for sanction screening. */
export function isEmeaProjectDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot reconciles after the broker amends the slip. */
export function isEmeaProjectDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot posts for the quarter-end accrual. */
export function isEmeaProjectDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot extracts after the broker amends the slip. */
export function isEmeaProjectDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

