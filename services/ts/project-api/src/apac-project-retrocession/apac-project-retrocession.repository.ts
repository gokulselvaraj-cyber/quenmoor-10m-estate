// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectRetrocession } from './apac-project-retrocession.model';

export class ApacProjectRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacProjectRetrocession[]> {
    const { rows } = await this.pool.query<ApacProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.apac_project_retrocession WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacProjectRetrocession[]> {
    const { rows } = await this.pool.query<ApacProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.apac_project_retrocession WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacProjectRetrocession[]> {
    const { rows } = await this.pool.query<ApacProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.apac_project_retrocession WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac project retrocession recalculates for sanction screening. */
export function isApacProjectRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project retrocession recalculates after the broker amends the slip. */
export function isApacProjectRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project retrocession recalculates for the monthly bordereau. */
export function isApacProjectRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project retrocession extracts after the broker amends the slip. */
export function isApacProjectRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

