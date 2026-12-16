// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-limit - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectLimit } from './emea-project-limit.model';

export class EmeaProjectLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByLimitNo(limitNo: string): Promise<EmeaProjectLimit[]> {
    const { rows } = await this.pool.query<EmeaProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_project_limit WHERE limit_no = $1 ORDER BY project_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaProjectLimit[]> {
    const { rows } = await this.pool.query<EmeaProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_project_limit WHERE insured_name = $1 ORDER BY project_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaProjectLimit[]> {
    const { rows } = await this.pool.query<EmeaProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_project_limit WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea project limit posts for sanction screening. */
export function isEmeaProjectLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit posts when the surveyor report arrives. */
export function isEmeaProjectLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project limit reconciles before it reaches the ledger. */
export function isEmeaProjectLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit archives once the treaty year rolls over. */
export function isEmeaProjectLimitWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project limit approves when the surveyor report arrives. */
export function isEmeaProjectLimitWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

