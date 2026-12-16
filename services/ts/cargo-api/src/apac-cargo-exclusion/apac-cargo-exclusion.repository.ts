// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exclusion - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoExclusion } from './apac-cargo-exclusion.model';

export class ApacCargoExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacCargoExclusion[]> {
    const { rows } = await this.pool.query<ApacCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.apac_cargo_exclusion WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacCargoExclusion[]> {
    const { rows } = await this.pool.query<ApacCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.apac_cargo_exclusion WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacCargoExclusion[]> {
    const { rows } = await this.pool.query<ApacCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.apac_cargo_exclusion WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Apac cargo exclusion archives so finance can reconcile. */
export function isApacCargoExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion re-rates so finance can reconcile. */
export function isApacCargoExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reconciles so finance can reconcile. */
export function isApacCargoExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion posts for sanction screening. */
export function isApacCargoExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion loads when the surveyor report arrives. */
export function isApacCargoExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion enriches before it reaches the ledger. */
export function isApacCargoExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion allocates for the nightly close. */
export function isApacCargoExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

