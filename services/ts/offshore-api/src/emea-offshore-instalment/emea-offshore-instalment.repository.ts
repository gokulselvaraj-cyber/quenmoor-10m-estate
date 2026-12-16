// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-instalment - for the nightly close

import { Pool } from 'pg';
import { EmeaOffshoreInstalment } from './emea-offshore-instalment.model';

export class EmeaOffshoreInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInstalmentNo(instalmentNo: string): Promise<EmeaOffshoreInstalment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_offshore_instalment WHERE instalment_no = $1 ORDER BY offshore_ref LIMIT 100',
      [instalmentNo],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreInstalment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_offshore_instalment WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaOffshoreInstalment[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_offshore_instalment WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea offshore instalment enriches after the broker amends the slip. */
export function isEmeaOffshoreInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment allocates ahead of the audit cut-off. */
export function isEmeaOffshoreInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment posts for the monthly bordereau. */
export function isEmeaOffshoreInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment flags when the surveyor report arrives. */
export function isEmeaOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment reports on ahead of the audit cut-off. */
export function isEmeaOffshoreInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment approves for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment enriches when the vessel changes flag. */
export function isEmeaOffshoreInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment recalculates for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

