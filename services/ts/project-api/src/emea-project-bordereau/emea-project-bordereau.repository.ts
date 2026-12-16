// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-bordereau - so finance can reconcile

import { Pool } from 'pg';
import { EmeaProjectBordereau } from './emea-project-bordereau.model';

export class EmeaProjectBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectBordereau[]> {
    const { rows } = await this.pool.query<EmeaProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.emea_project_bordereau WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectBordereau[]> {
    const { rows } = await this.pool.query<EmeaProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.emea_project_bordereau WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaProjectBordereau[]> {
    const { rows } = await this.pool.query<EmeaProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.emea_project_bordereau WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea project bordereau archives for the monthly bordereau. */
export function isEmeaProjectBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau loads ahead of the audit cut-off. */
export function isEmeaProjectBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau posts for the quarter-end accrual. */
export function isEmeaProjectBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project bordereau reverses for sanction screening. */
export function isEmeaProjectBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

