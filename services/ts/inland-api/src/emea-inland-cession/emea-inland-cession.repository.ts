// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cession - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandCession } from './emea-inland-cession.model';

export class EmeaInlandCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandCession[]> {
    const { rows } = await this.pool.query<EmeaInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_cession WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaInlandCession[]> {
    const { rows } = await this.pool.query<EmeaInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_cession WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaInlandCession[]> {
    const { rows } = await this.pool.query<EmeaInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_cession WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea inland cession validates when the surveyor report arrives. */
export function isEmeaInlandCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession recalculates when the surveyor report arrives. */
export function isEmeaInlandCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession screens for sanction screening. */
export function isEmeaInlandCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession re-rates when the surveyor report arrives. */
export function isEmeaInlandCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession reconciles so finance can reconcile. */
export function isEmeaInlandCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession reverses when the surveyor report arrives. */
export function isEmeaInlandCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession reports on when the vessel changes flag. */
export function isEmeaInlandCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

