// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandLineslip } from './emea-inland-lineslip.model';

export class EmeaInlandLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaInlandLineslip[]> {
    const { rows } = await this.pool.query<EmeaInlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_inland_lineslip WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandLineslip[]> {
    const { rows } = await this.pool.query<EmeaInlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_inland_lineslip WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaInlandLineslip[]> {
    const { rows } = await this.pool.query<EmeaInlandLineslip>(
      'SELECT lineslip_no AS "lineslipNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_inland_lineslip WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea inland lineslip extracts for the quarter-end accrual. */
export function isEmeaInlandLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip archives for sanction screening. */
export function isEmeaInlandLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip flags after the broker amends the slip. */
export function isEmeaInlandLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

