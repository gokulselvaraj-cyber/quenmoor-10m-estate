// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-treaty - for sanction screening

import { Pool } from 'pg';
import { ApacCargoTreaty } from './apac-cargo-treaty.model';

export class ApacCargoTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacCargoTreaty[]> {
    const { rows } = await this.pool.query<ApacCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", priority AS "priority", gross_amount AS "grossAmount" FROM qnm.apac_cargo_treaty WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacCargoTreaty[]> {
    const { rows } = await this.pool.query<ApacCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", priority AS "priority", gross_amount AS "grossAmount" FROM qnm.apac_cargo_treaty WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<ApacCargoTreaty[]> {
    const { rows } = await this.pool.query<ApacCargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", priority AS "priority", gross_amount AS "grossAmount" FROM qnm.apac_cargo_treaty WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac cargo treaty flags when the vessel changes flag. */
export function isApacCargoTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty approves for the claims handler queue. */
export function isApacCargoTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty allocates so finance can reconcile. */
export function isApacCargoTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty re-rates when the surveyor report arrives. */
export function isApacCargoTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty posts once the treaty year rolls over. */
export function isApacCargoTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty re-rates for the nightly close. */
export function isApacCargoTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

