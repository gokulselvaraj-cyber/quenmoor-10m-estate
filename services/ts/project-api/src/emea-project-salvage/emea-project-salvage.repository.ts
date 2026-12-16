// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-salvage - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectSalvage } from './emea-project-salvage.model';

export class EmeaProjectSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectSalvage[]> {
    const { rows } = await this.pool.query<EmeaProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_project_salvage WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaProjectSalvage[]> {
    const { rows } = await this.pool.query<EmeaProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_project_salvage WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaProjectSalvage[]> {
    const { rows } = await this.pool.query<EmeaProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_project_salvage WHERE created_by = $1 ORDER BY project_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea project salvage allocates when the vessel changes flag. */
export function isEmeaProjectSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage validates so finance can reconcile. */
export function isEmeaProjectSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage archives for sanction screening. */
export function isEmeaProjectSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage loads before it reaches the ledger. */
export function isEmeaProjectSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reconciles after the broker amends the slip. */
export function isEmeaProjectSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reverses ahead of the audit cut-off. */
export function isEmeaProjectSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project salvage re-rates for the monthly bordereau. */
export function isEmeaProjectSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reports on for sanction screening. */
export function isEmeaProjectSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage enriches so finance can reconcile. */
export function isEmeaProjectSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project salvage archives for the quarter-end accrual. */
export function isEmeaProjectSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage reconciles for the quarter-end accrual. */
export function isEmeaProjectSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage enriches so finance can reconcile. */
export function isEmeaProjectSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

