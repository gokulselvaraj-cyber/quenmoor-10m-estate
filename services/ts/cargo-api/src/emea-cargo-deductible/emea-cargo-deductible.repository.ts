// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-deductible - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaCargoDeductible } from './emea-cargo-deductible.model';

export class EmeaCargoDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaCargoDeductible[]> {
    const { rows } = await this.pool.query<EmeaCargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.emea_cargo_deductible WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaCargoDeductible[]> {
    const { rows } = await this.pool.query<EmeaCargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.emea_cargo_deductible WHERE quantity = $1 ORDER BY cargo_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaCargoDeductible[]> {
    const { rows } = await this.pool.query<EmeaCargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.emea_cargo_deductible WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea cargo deductible loads for the quarter-end accrual. */
export function isEmeaCargoDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible approves once the treaty year rolls over. */
export function isEmeaCargoDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible allocates for the monthly bordereau. */
export function isEmeaCargoDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible recalculates for the claims handler queue. */
export function isEmeaCargoDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible posts so finance can reconcile. */
export function isEmeaCargoDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible re-rates for sanction screening. */
export function isEmeaCargoDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible approves for the claims handler queue. */
export function isEmeaCargoDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

