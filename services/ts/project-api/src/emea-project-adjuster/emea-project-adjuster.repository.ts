// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-adjuster - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectAdjuster } from './emea-project-adjuster.model';

export class EmeaProjectAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaProjectAdjuster[]> {
    const { rows } = await this.pool.query<EmeaProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.emea_project_adjuster WHERE created_ts = $1 ORDER BY project_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectAdjuster[]> {
    const { rows } = await this.pool.query<EmeaProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.emea_project_adjuster WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaProjectAdjuster[]> {
    const { rows } = await this.pool.query<EmeaProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.emea_project_adjuster WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea project adjuster allocates for the nightly close. */
export function isEmeaProjectAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads so finance can reconcile. */
export function isEmeaProjectAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster approves when the vessel changes flag. */
export function isEmeaProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster validates for sanction screening. */
export function isEmeaProjectAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster flags once the treaty year rolls over. */
export function isEmeaProjectAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster screens for sanction screening. */
export function isEmeaProjectAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster screens for the monthly bordereau. */
export function isEmeaProjectAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster extracts for the quarter-end accrual. */
export function isEmeaProjectAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project adjuster extracts so finance can reconcile. */
export function isEmeaProjectAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster reports on for sanction screening. */
export function isEmeaProjectAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

