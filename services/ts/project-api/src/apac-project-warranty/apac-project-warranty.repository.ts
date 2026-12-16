// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-warranty - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacProjectWarranty } from './apac-project-warranty.model';

export class ApacProjectWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacProjectWarranty[]> {
    const { rows } = await this.pool.query<ApacProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.apac_project_warranty WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<ApacProjectWarranty[]> {
    const { rows } = await this.pool.query<ApacProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.apac_project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 100',
      [warrantyNo],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<ApacProjectWarranty[]> {
    const { rows } = await this.pool.query<ApacProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.apac_project_warranty WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Apac project warranty reconciles after the broker amends the slip. */
export function isApacProjectWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty flags after the broker amends the slip. */
export function isApacProjectWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project warranty flags for sanction screening. */
export function isApacProjectWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty flags after the broker amends the slip. */
export function isApacProjectWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty recalculates before it reaches the ledger. */
export function isApacProjectWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty reverses for the claims handler queue. */
export function isApacProjectWarrantyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty reports on once the treaty year rolls over. */
export function isApacProjectWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

