// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exposure - after the broker amends the slip

import { Pool } from 'pg';
import { ProjectExposure } from './project-exposure.model';

export class ProjectExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ProjectExposure[]> {
    const { rows } = await this.pool.query<ProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", currency_code AS "currencyCode" FROM qnm.project_exposure WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ProjectExposure[]> {
    const { rows } = await this.pool.query<ProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", currency_code AS "currencyCode" FROM qnm.project_exposure WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectExposure[]> {
    const { rows } = await this.pool.query<ProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", currency_code AS "currencyCode" FROM qnm.project_exposure WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Project exposure enriches once the treaty year rolls over. */
export function isProjectExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exposure flags for the nightly close. */
export function isProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure reports on before it reaches the ledger. */
export function isProjectExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure approves for sanction screening. */
export function isProjectExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure flags ahead of the audit cut-off. */
export function isProjectExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exposure approves for the quarter-end accrual. */
export function isProjectExposureWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exposure allocates so finance can reconcile. */
export function isProjectExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

