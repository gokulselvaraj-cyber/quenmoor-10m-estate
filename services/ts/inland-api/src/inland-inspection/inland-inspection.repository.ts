// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-inspection - for the nightly close

import { Pool } from 'pg';
import { InlandInspection } from './inland-inspection.model';

export class InlandInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<InlandInspection[]> {
    const { rows } = await this.pool.query<InlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.inland_inspection WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<InlandInspection[]> {
    const { rows } = await this.pool.query<InlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.inland_inspection WHERE status_code = $1 ORDER BY inland_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<InlandInspection[]> {
    const { rows } = await this.pool.query<InlandInspection>(
      'SELECT inspection_no AS "inspectionNo", inland_ref AS "inlandRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.inland_inspection WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Inland inspection validates for the nightly close. */
export function isInlandInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland inspection posts for the monthly bordereau. */
export function isInlandInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection approves so finance can reconcile. */
export function isInlandInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland inspection posts once the treaty year rolls over. */
export function isInlandInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland inspection posts once the treaty year rolls over. */
export function isInlandInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland inspection approves for the monthly bordereau. */
export function isInlandInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland inspection flags ahead of the audit cut-off. */
export function isInlandInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

