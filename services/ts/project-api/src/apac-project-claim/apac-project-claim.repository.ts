// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-claim - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectClaim } from './apac-project-claim.model';

export class ApacProjectClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacProjectClaim[]> {
    const { rows } = await this.pool.query<ApacProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.apac_project_claim WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacProjectClaim[]> {
    const { rows } = await this.pool.query<ApacProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.apac_project_claim WHERE effective_date = $1 ORDER BY project_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacProjectClaim[]> {
    const { rows } = await this.pool.query<ApacProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.apac_project_claim WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac project claim flags for sanction screening. */
export function isApacProjectClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim allocates once the treaty year rolls over. */
export function isApacProjectClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project claim reconciles so finance can reconcile. */
export function isApacProjectClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project claim enriches once the treaty year rolls over. */
export function isApacProjectClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project claim flags for the nightly close. */
export function isApacProjectClaimWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim validates for the claims handler queue. */
export function isApacProjectClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project claim enriches for the claims handler queue. */
export function isApacProjectClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

