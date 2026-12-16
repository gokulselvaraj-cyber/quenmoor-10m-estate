// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-binder - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaInlandBinder } from './emea-inland-binder.model';

export class EmeaInlandBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaInlandBinder[]> {
    const { rows } = await this.pool.query<EmeaInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", lien_flag AS "lienFlag" FROM qnm.emea_inland_binder WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByBinderNo(binderNo: string): Promise<EmeaInlandBinder[]> {
    const { rows } = await this.pool.query<EmeaInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", lien_flag AS "lienFlag" FROM qnm.emea_inland_binder WHERE binder_no = $1 ORDER BY inland_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaInlandBinder[]> {
    const { rows } = await this.pool.query<EmeaInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", lien_flag AS "lienFlag" FROM qnm.emea_inland_binder WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea inland binder extracts when the vessel changes flag. */
export function isEmeaInlandBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder screens once the treaty year rolls over. */
export function isEmeaInlandBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder validates ahead of the audit cut-off. */
export function isEmeaInlandBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

