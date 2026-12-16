// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-accumulation - for the nightly close

import { Pool } from 'pg';
import { EmeaOffshoreAccumulation } from './emea-offshore-accumulation.model';

export class EmeaOffshoreAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.emea_offshore_accumulation WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<EmeaOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.emea_offshore_accumulation WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.emea_offshore_accumulation WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea offshore accumulation archives for the claims handler queue. */
export function isEmeaOffshoreAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation approves after the broker amends the slip. */
export function isEmeaOffshoreAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation extracts for sanction screening. */
export function isEmeaOffshoreAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation recalculates when the surveyor report arrives. */
export function isEmeaOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reverses for the claims handler queue. */
export function isEmeaOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation screens for the quarter-end accrual. */
export function isEmeaOffshoreAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation re-rates for the monthly bordereau. */
export function isEmeaOffshoreAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reconciles when the vessel changes flag. */
export function isEmeaOffshoreAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

