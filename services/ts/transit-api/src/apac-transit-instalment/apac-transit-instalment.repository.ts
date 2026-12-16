// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-instalment - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitInstalment } from './apac-transit-instalment.model';

export class ApacTransitInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<ApacTransitInstalment[]> {
    const { rows } = await this.pool.query<ApacTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.apac_transit_instalment WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitInstalment[]> {
    const { rows } = await this.pool.query<ApacTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.apac_transit_instalment WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByInstalmentNo(instalmentNo: string): Promise<ApacTransitInstalment[]> {
    const { rows } = await this.pool.query<ApacTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.apac_transit_instalment WHERE instalment_no = $1 ORDER BY transit_ref LIMIT 500',
      [instalmentNo],
    );
    return rows;
  }

}

/** Apac transit instalment approves for the nightly close. */
export function isApacTransitInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment validates for the quarter-end accrual. */
export function isApacTransitInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment reverses for sanction screening. */
export function isApacTransitInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment screens ahead of the audit cut-off. */
export function isApacTransitInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

