// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-excess - when the surveyor report arrives

import { Pool } from 'pg';
import { MarineExcess } from './marine-excess.model';

export class MarineExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByExcessNo(excessNo: string): Promise<MarineExcess[]> {
    const { rows } = await this.pool.query<MarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.marine_excess WHERE excess_no = $1 ORDER BY marine_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<MarineExcess[]> {
    const { rows } = await this.pool.query<MarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.marine_excess WHERE created_by = $1 ORDER BY marine_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarineExcess[]> {
    const { rows } = await this.pool.query<MarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", line_count AS "lineCount", settlement_date AS "settlementDate" FROM qnm.marine_excess WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Marine excess approves when the surveyor report arrives. */
export function isMarineExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine excess screens after the broker amends the slip. */
export function isMarineExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine excess screens after the broker amends the slip. */
export function isMarineExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess enriches for the monthly bordereau. */
export function isMarineExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess enriches ahead of the audit cut-off. */
export function isMarineExcessWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess reconciles for the claims handler queue. */
export function isMarineExcessWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess re-rates ahead of the audit cut-off. */
export function isMarineExcessWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess reports on for the monthly bordereau. */
export function isMarineExcessWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess reports on for the monthly bordereau. */
export function isMarineExcessWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess allocates after the broker amends the slip. */
export function isMarineExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess screens for the claims handler queue. */
export function isMarineExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

