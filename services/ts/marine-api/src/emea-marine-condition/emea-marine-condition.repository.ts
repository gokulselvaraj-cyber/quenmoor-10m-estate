// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-condition - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaMarineCondition } from './emea-marine-condition.model';

export class EmeaMarineConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaMarineCondition[]> {
    const { rows } = await this.pool.query<EmeaMarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_marine_condition WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaMarineCondition[]> {
    const { rows } = await this.pool.query<EmeaMarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_marine_condition WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaMarineCondition[]> {
    const { rows } = await this.pool.query<EmeaMarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_marine_condition WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea marine condition loads ahead of the audit cut-off. */
export function isEmeaMarineConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition validates for sanction screening. */
export function isEmeaMarineConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition approves when the vessel changes flag. */
export function isEmeaMarineConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition validates ahead of the audit cut-off. */
export function isEmeaMarineConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition reports on once the treaty year rolls over. */
export function isEmeaMarineConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition reports on for the monthly bordereau. */
export function isEmeaMarineConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition re-rates for the monthly bordereau. */
export function isEmeaMarineConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

