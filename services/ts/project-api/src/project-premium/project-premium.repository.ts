// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-premium - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectPremium } from './project-premium.model';

export class ProjectPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ProjectPremium[]> {
    const { rows } = await this.pool.query<ProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.project_premium WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ProjectPremium[]> {
    const { rows } = await this.pool.query<ProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.project_premium WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectPremium[]> {
    const { rows } = await this.pool.query<ProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.project_premium WHERE net_amount = $1 ORDER BY project_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Project premium reports on so finance can reconcile. */
export function isProjectPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project premium flags so finance can reconcile. */
export function isProjectPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium archives when the surveyor report arrives. */
export function isProjectPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium allocates when the surveyor report arrives. */
export function isProjectPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium flags for the claims handler queue. */
export function isProjectPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium approves for the quarter-end accrual. */
export function isProjectPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium screens so finance can reconcile. */
export function isProjectPremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium flags for sanction screening. */
export function isProjectPremiumWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium reverses for sanction screening. */
export function isProjectPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project premium screens for the claims handler queue. */
export function isProjectPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project premium validates for the quarter-end accrual. */
export function isProjectPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

