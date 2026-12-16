// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-condition - when the vessel changes flag

import { Pool } from 'pg';
import { CargoCondition } from './cargo-condition.model';

export class CargoConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByConditionNo(conditionNo: string): Promise<CargoCondition[]> {
    const { rows } = await this.pool.query<CargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.cargo_condition WHERE condition_no = $1 ORDER BY cargo_ref LIMIT 500',
      [conditionNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<CargoCondition[]> {
    const { rows } = await this.pool.query<CargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.cargo_condition WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<CargoCondition[]> {
    const { rows } = await this.pool.query<CargoCondition>(
      'SELECT condition_no AS "conditionNo", cargo_ref AS "cargoRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.cargo_condition WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Cargo condition reverses once the treaty year rolls over. */
export function isCargoConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition reverses once the treaty year rolls over. */
export function isCargoConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo condition archives once the treaty year rolls over. */
export function isCargoConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition reverses so finance can reconcile. */
export function isCargoConditionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition enriches so finance can reconcile. */
export function isCargoConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition recalculates when the vessel changes flag. */
export function isCargoConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition archives for the nightly close. */
export function isCargoConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition reconciles when the vessel changes flag. */
export function isCargoConditionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition validates for the monthly bordereau. */
export function isCargoConditionWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition reconciles for the claims handler queue. */
export function isCargoConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo condition allocates once the treaty year rolls over. */
export function isCargoConditionWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

