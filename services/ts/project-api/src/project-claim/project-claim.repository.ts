// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-claim - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectClaim } from './project-claim.model';

export class ProjectClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectClaim[]> {
    const { rows } = await this.pool.query<ProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.project_claim WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ProjectClaim[]> {
    const { rows } = await this.pool.query<ProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.project_claim WHERE approved_flag = $1 ORDER BY project_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ProjectClaim[]> {
    const { rows } = await this.pool.query<ProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.project_claim WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Project claim validates when the vessel changes flag. */
export function isProjectClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim enriches when the surveyor report arrives. */
export function isProjectClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim archives so finance can reconcile. */
export function isProjectClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim screens so finance can reconcile. */
export function isProjectClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim enriches for the nightly close. */
export function isProjectClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim archives before it reaches the ledger. */
export function isProjectClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim approves ahead of the audit cut-off. */
export function isProjectClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim flags for the claims handler queue. */
export function isProjectClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim loads for sanction screening. */
export function isProjectClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim allocates for the monthly bordereau. */
export function isProjectClaimWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim approves so finance can reconcile. */
export function isProjectClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

