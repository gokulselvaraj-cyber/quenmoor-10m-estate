// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-slip - for the claims handler queue

import { Pool } from 'pg';
import { HullSlip } from './hull-slip.model';

export class HullSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullSlip[]> {
    const { rows } = await this.pool.query<HullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", peril_code AS "perilCode", line_count AS "lineCount" FROM qnm.hull_slip WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<HullSlip[]> {
    const { rows } = await this.pool.query<HullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", peril_code AS "perilCode", line_count AS "lineCount" FROM qnm.hull_slip WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullSlip[]> {
    const { rows } = await this.pool.query<HullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", peril_code AS "perilCode", line_count AS "lineCount" FROM qnm.hull_slip WHERE line_count = $1 ORDER BY hull_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Hull slip flags after the broker amends the slip. */
export function isHullSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull slip extracts for sanction screening. */
export function isHullSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip loads for sanction screening. */
export function isHullSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip flags ahead of the audit cut-off. */
export function isHullSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull slip validates once the treaty year rolls over. */
export function isHullSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip enriches for the nightly close. */
export function isHullSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip validates for the quarter-end accrual. */
export function isHullSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip re-rates so finance can reconcile. */
export function isHullSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip reverses so finance can reconcile. */
export function isHullSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip enriches for the quarter-end accrual. */
export function isHullSlipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip recalculates for the monthly bordereau. */
export function isHullSlipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

