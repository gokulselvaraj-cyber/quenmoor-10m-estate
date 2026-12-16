// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-rate - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectRate } from './emea-project-rate.model';

export class EmeaProjectRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<EmeaProjectRate[]> {
    const { rows } = await this.pool.query<EmeaProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.emea_project_rate WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaProjectRate[]> {
    const { rows } = await this.pool.query<EmeaProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.emea_project_rate WHERE contact_email = $1 ORDER BY project_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<EmeaProjectRate[]> {
    const { rows } = await this.pool.query<EmeaProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.emea_project_rate WHERE contact_email = $1 ORDER BY project_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea project rate screens for the nightly close. */
export function isEmeaProjectRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate validates so finance can reconcile. */
export function isEmeaProjectRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate reconciles for the monthly bordereau. */
export function isEmeaProjectRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate screens for the nightly close. */
export function isEmeaProjectRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate enriches after the broker amends the slip. */
export function isEmeaProjectRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate validates for the monthly bordereau. */
export function isEmeaProjectRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate recalculates for the monthly bordereau. */
export function isEmeaProjectRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate validates ahead of the audit cut-off. */
export function isEmeaProjectRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate approves when the surveyor report arrives. */
export function isEmeaProjectRateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate posts when the surveyor report arrives. */
export function isEmeaProjectRateWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate screens once the treaty year rolls over. */
export function isEmeaProjectRateWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate reports on when the vessel changes flag. */
export function isEmeaProjectRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

