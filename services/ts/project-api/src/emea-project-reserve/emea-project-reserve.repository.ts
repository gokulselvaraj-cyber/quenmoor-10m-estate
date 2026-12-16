// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reserve - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaProjectReserve } from './emea-project-reserve.model';

export class EmeaProjectReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveNo(reserveNo: string): Promise<EmeaProjectReserve[]> {
    const { rows } = await this.pool.query<EmeaProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", contact_email AS "contactEmail", treaty_ref AS "treatyRef" FROM qnm.emea_project_reserve WHERE reserve_no = $1 ORDER BY project_ref LIMIT 500',
      [reserveNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaProjectReserve[]> {
    const { rows } = await this.pool.query<EmeaProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", contact_email AS "contactEmail", treaty_ref AS "treatyRef" FROM qnm.emea_project_reserve WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaProjectReserve[]> {
    const { rows } = await this.pool.query<EmeaProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", contact_email AS "contactEmail", treaty_ref AS "treatyRef" FROM qnm.emea_project_reserve WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea project reserve flags when the surveyor report arrives. */
export function isEmeaProjectReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags when the vessel changes flag. */
export function isEmeaProjectReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve posts ahead of the audit cut-off. */
export function isEmeaProjectReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

