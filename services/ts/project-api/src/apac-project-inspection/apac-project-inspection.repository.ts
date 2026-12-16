// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-inspection - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectInspection } from './apac-project-inspection.model';

export class ApacProjectInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacProjectInspection[]> {
    const { rows } = await this.pool.query<ApacProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_project_inspection WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacProjectInspection[]> {
    const { rows } = await this.pool.query<ApacProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_project_inspection WHERE expiry_date = $1 ORDER BY project_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectInspection[]> {
    const { rows } = await this.pool.query<ApacProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_project_inspection WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac project inspection allocates after the broker amends the slip. */
export function isApacProjectInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection loads before it reaches the ledger. */
export function isApacProjectInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection approves when the vessel changes flag. */
export function isApacProjectInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection approves for the quarter-end accrual. */
export function isApacProjectInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection re-rates ahead of the audit cut-off. */
export function isApacProjectInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project inspection loads when the surveyor report arrives. */
export function isApacProjectInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection validates when the vessel changes flag. */
export function isApacProjectInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection allocates for the claims handler queue. */
export function isApacProjectInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection enriches once the treaty year rolls over. */
export function isApacProjectInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection approves for the monthly bordereau. */
export function isApacProjectInspectionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

