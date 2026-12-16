// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-port - so finance can reconcile

import { Pool } from 'pg';
import { ApacLiabilityPort } from './apac-liability-port.model';

export class ApacLiabilityPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacLiabilityPort[]> {
    const { rows } = await this.pool.query<ApacLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_port WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityPort[]> {
    const { rows } = await this.pool.query<ApacLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_port WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByLiabilityRef2(liabilityRef: string): Promise<ApacLiabilityPort[]> {
    const { rows } = await this.pool.query<ApacLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_port WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

}

/** Apac liability port enriches for sanction screening. */
export function isApacLiabilityPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port recalculates so finance can reconcile. */
export function isApacLiabilityPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port allocates for the claims handler queue. */
export function isApacLiabilityPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability port extracts for the claims handler queue. */
export function isApacLiabilityPortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability port approves for the claims handler queue. */
export function isApacLiabilityPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

