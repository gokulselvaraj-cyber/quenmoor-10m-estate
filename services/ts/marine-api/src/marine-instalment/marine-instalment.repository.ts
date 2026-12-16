// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { MarineInstalment } from './marine-instalment.model';

export class MarineInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<MarineInstalment[]> {
    const { rows } = await this.pool.query<MarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.marine_instalment WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineInstalment[]> {
    const { rows } = await this.pool.query<MarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.marine_instalment WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<MarineInstalment[]> {
    const { rows } = await this.pool.query<MarineInstalment>(
      'SELECT instalment_no AS "instalmentNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", surveyor_ref AS "surveyorRef" FROM qnm.marine_instalment WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Marine instalment recalculates for sanction screening. */
export function isMarineInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine instalment allocates when the surveyor report arrives. */
export function isMarineInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment recalculates for the quarter-end accrual. */
export function isMarineInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine instalment enriches after the broker amends the slip. */
export function isMarineInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment screens for the monthly bordereau. */
export function isMarineInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment reverses for sanction screening. */
export function isMarineInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment approves so finance can reconcile. */
export function isMarineInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine instalment validates after the broker amends the slip. */
export function isMarineInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

