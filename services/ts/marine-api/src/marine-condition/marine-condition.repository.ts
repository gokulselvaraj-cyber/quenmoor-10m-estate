// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-condition - after the broker amends the slip

import { Pool } from 'pg';
import { MarineCondition } from './marine-condition.model';

export class MarineConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<MarineCondition[]> {
    const { rows } = await this.pool.query<MarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.marine_condition WHERE peril_code = $1 ORDER BY marine_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<MarineCondition[]> {
    const { rows } = await this.pool.query<MarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.marine_condition WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarineCondition[]> {
    const { rows } = await this.pool.query<MarineCondition>(
      'SELECT condition_no AS "conditionNo", marine_ref AS "marineRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.marine_condition WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Marine condition screens after the broker amends the slip. */
export function isMarineConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition enriches for the nightly close. */
export function isMarineConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition extracts for the nightly close. */
export function isMarineConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition reverses for sanction screening. */
export function isMarineConditionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition allocates for the quarter-end accrual. */
export function isMarineConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition reverses for sanction screening. */
export function isMarineConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine condition extracts for the claims handler queue. */
export function isMarineConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition recalculates for sanction screening. */
export function isMarineConditionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

