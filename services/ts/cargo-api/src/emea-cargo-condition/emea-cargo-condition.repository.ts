// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-condition - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaCargoCondition } from './emea-cargo-condition.model';

export class EmeaCargoConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoCondition[]> {
    const { rows } = await this.pool.query<EmeaCargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_cargo_condition WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaCargoCondition[]> {
    const { rows } = await this.pool.query<EmeaCargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_cargo_condition WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<EmeaCargoCondition[]> {
    const { rows } = await this.pool.query<EmeaCargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.emea_cargo_condition WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea cargo condition archives ahead of the audit cut-off. */
export function isEmeaCargoConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reverses for the nightly close. */
export function isEmeaCargoConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reverses for the claims handler queue. */
export function isEmeaCargoConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reverses ahead of the audit cut-off. */
export function isEmeaCargoConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition validates when the vessel changes flag. */
export function isEmeaCargoConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition flags when the surveyor report arrives. */
export function isEmeaCargoConditionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reconciles when the surveyor report arrives. */
export function isEmeaCargoConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition validates for the nightly close. */
export function isEmeaCargoConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

