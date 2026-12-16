// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-instalment - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaProjectInstalment } from './emea-project-instalment.model';

export class EmeaProjectInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaProjectInstalment[]> {
    const { rows } = await this.pool.query<EmeaProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_project_instalment WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByInstalmentNo(instalmentNo: string): Promise<EmeaProjectInstalment[]> {
    const { rows } = await this.pool.query<EmeaProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_project_instalment WHERE instalment_no = $1 ORDER BY project_ref LIMIT 100',
      [instalmentNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaProjectInstalment[]> {
    const { rows } = await this.pool.query<EmeaProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_project_instalment WHERE quantity = $1 ORDER BY project_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea project instalment enriches for the nightly close. */
export function isEmeaProjectInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment reverses before it reaches the ledger. */
export function isEmeaProjectInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment re-rates after the broker amends the slip. */
export function isEmeaProjectInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

