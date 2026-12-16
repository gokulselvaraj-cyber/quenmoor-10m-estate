// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-port - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectPort } from './emea-project-port.model';

export class EmeaProjectPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectPort[]> {
    const { rows } = await this.pool.query<EmeaProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_port WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaProjectPort[]> {
    const { rows } = await this.pool.query<EmeaProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_port WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectPort[]> {
    const { rows } = await this.pool.query<EmeaProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_port WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project port posts for the monthly bordereau. */
export function isEmeaProjectPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port re-rates for the claims handler queue. */
export function isEmeaProjectPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project port posts for the nightly close. */
export function isEmeaProjectPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project port posts when the surveyor report arrives. */
export function isEmeaProjectPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port archives when the vessel changes flag. */
export function isEmeaProjectPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port allocates once the treaty year rolls over. */
export function isEmeaProjectPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port archives for the claims handler queue. */
export function isEmeaProjectPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project port re-rates so finance can reconcile. */
export function isEmeaProjectPortWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

