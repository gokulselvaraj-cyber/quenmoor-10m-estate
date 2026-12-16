// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-instalment - for the nightly close

import { Pool } from 'pg';
import { ApacMarineInstalment } from './apac-marine-instalment.model';

export class ApacMarineInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacMarineInstalment[]> {
    const { rows } = await this.pool.query<ApacMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", rate_pct AS "ratePct", contact_email AS "contactEmail" FROM qnm.apac_marine_instalment WHERE quantity = $1 ORDER BY marine_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacMarineInstalment[]> {
    const { rows } = await this.pool.query<ApacMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", rate_pct AS "ratePct", contact_email AS "contactEmail" FROM qnm.apac_marine_instalment WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacMarineInstalment[]> {
    const { rows } = await this.pool.query<ApacMarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", rate_pct AS "ratePct", contact_email AS "contactEmail" FROM qnm.apac_marine_instalment WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Apac marine instalment approves when the surveyor report arrives. */
export function isApacMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment reports on when the surveyor report arrives. */
export function isApacMarineInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment loads ahead of the audit cut-off. */
export function isApacMarineInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment screens when the vessel changes flag. */
export function isApacMarineInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment extracts for the claims handler queue. */
export function isApacMarineInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment archives so finance can reconcile. */
export function isApacMarineInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment loads for the monthly bordereau. */
export function isApacMarineInstalmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

