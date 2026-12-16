// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectAccumulation } from './emea-project-accumulation.model';

export class EmeaProjectAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectAccumulation[]> {
    const { rows } = await this.pool.query<EmeaProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.emea_project_accumulation WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectAccumulation[]> {
    const { rows } = await this.pool.query<EmeaProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.emea_project_accumulation WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaProjectAccumulation[]> {
    const { rows } = await this.pool.query<EmeaProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.emea_project_accumulation WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea project accumulation approves for the quarter-end accrual. */
export function isEmeaProjectAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation archives after the broker amends the slip. */
export function isEmeaProjectAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reverses for the monthly bordereau. */
export function isEmeaProjectAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation re-rates for the monthly bordereau. */
export function isEmeaProjectAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation posts so finance can reconcile. */
export function isEmeaProjectAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation validates before it reaches the ledger. */
export function isEmeaProjectAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reconciles for sanction screening. */
export function isEmeaProjectAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation archives for the nightly close. */
export function isEmeaProjectAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reverses for the nightly close. */
export function isEmeaProjectAccumulationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation screens for the claims handler queue. */
export function isEmeaProjectAccumulationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

