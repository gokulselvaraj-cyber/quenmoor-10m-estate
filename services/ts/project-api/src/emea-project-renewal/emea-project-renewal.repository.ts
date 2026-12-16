// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-renewal - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectRenewal } from './emea-project-renewal.model';

export class EmeaProjectRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaProjectRenewal[]> {
    const { rows } = await this.pool.query<EmeaProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", status_code AS "statusCode", priority AS "priority" FROM qnm.emea_project_renewal WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaProjectRenewal[]> {
    const { rows } = await this.pool.query<EmeaProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", status_code AS "statusCode", priority AS "priority" FROM qnm.emea_project_renewal WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectRenewal[]> {
    const { rows } = await this.pool.query<EmeaProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", status_code AS "statusCode", priority AS "priority" FROM qnm.emea_project_renewal WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project renewal reverses for sanction screening. */
export function isEmeaProjectRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal enriches for sanction screening. */
export function isEmeaProjectRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal screens for the nightly close. */
export function isEmeaProjectRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal validates for the quarter-end accrual. */
export function isEmeaProjectRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal screens for the monthly bordereau. */
export function isEmeaProjectRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal recalculates for the quarter-end accrual. */
export function isEmeaProjectRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal allocates for sanction screening. */
export function isEmeaProjectRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal validates before it reaches the ledger. */
export function isEmeaProjectRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal reverses for the monthly bordereau. */
export function isEmeaProjectRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal allocates when the vessel changes flag. */
export function isEmeaProjectRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

