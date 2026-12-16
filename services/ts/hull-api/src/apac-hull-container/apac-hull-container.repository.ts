// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-container - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullContainer } from './apac-hull-container.model';

export class ApacHullContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacHullContainer[]> {
    const { rows } = await this.pool.query<ApacHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.apac_hull_container WHERE priority = $1 ORDER BY hull_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacHullContainer[]> {
    const { rows } = await this.pool.query<ApacHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.apac_hull_container WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacHullContainer[]> {
    const { rows } = await this.pool.query<ApacHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", contact_email AS "contactEmail", priority AS "priority" FROM qnm.apac_hull_container WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac hull container recalculates after the broker amends the slip. */
export function isApacHullContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container enriches before it reaches the ledger. */
export function isApacHullContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container reverses for the monthly bordereau. */
export function isApacHullContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container flags for the monthly bordereau. */
export function isApacHullContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container flags for sanction screening. */
export function isApacHullContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container flags for the quarter-end accrual. */
export function isApacHullContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull container loads ahead of the audit cut-off. */
export function isApacHullContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container loads for the nightly close. */
export function isApacHullContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull container flags when the vessel changes flag. */
export function isApacHullContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container reports on for the nightly close. */
export function isApacHullContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull container validates for sanction screening. */
export function isApacHullContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

