// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-slip - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullSlip } from './apac-hull-slip.model';

export class ApacHullSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullSlip[]> {
    const { rows } = await this.pool.query<ApacHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_hull_slip WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ApacHullSlip[]> {
    const { rows } = await this.pool.query<ApacHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_hull_slip WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacHullSlip[]> {
    const { rows } = await this.pool.query<ApacHullSlip>(
      'SELECT slip_no AS "slipNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.apac_hull_slip WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Apac hull slip approves so finance can reconcile. */
export function isApacHullSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip posts before it reaches the ledger. */
export function isApacHullSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

