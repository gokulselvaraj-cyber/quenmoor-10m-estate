// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-slip - for sanction screening

import { Pool } from 'pg';
import { MarineSlip } from './marine-slip.model';

export class MarineSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<MarineSlip[]> {
    const { rows } = await this.pool.query<MarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", rate_pct AS "ratePct", voyage_ref AS "voyageRef" FROM qnm.marine_slip WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<MarineSlip[]> {
    const { rows } = await this.pool.query<MarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", rate_pct AS "ratePct", voyage_ref AS "voyageRef" FROM qnm.marine_slip WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineSlip[]> {
    const { rows } = await this.pool.query<MarineSlip>(
      'SELECT slip_no AS "slipNo", marine_ref AS "marineRef", rate_pct AS "ratePct", voyage_ref AS "voyageRef" FROM qnm.marine_slip WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Marine slip re-rates for the claims handler queue. */
export function isMarineSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine slip validates ahead of the audit cut-off. */
export function isMarineSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine slip extracts when the vessel changes flag. */
export function isMarineSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine slip flags so finance can reconcile. */
export function isMarineSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip flags for the quarter-end accrual. */
export function isMarineSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip allocates once the treaty year rolls over. */
export function isMarineSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip recalculates for sanction screening. */
export function isMarineSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip re-rates for the nightly close. */
export function isMarineSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine slip flags ahead of the audit cut-off. */
export function isMarineSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip loads before it reaches the ledger. */
export function isMarineSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

