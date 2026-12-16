// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-slip - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreSlip } from './offshore-slip.model';

export class OffshoreSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<OffshoreSlip[]> {
    const { rows } = await this.pool.query<OffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_slip WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<OffshoreSlip[]> {
    const { rows } = await this.pool.query<OffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_slip WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreSlip[]> {
    const { rows } = await this.pool.query<OffshoreSlip>(
      'SELECT slip_no AS "slipNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_slip WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Offshore slip flags for the monthly bordereau. */
export function isOffshoreSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip validates so finance can reconcile. */
export function isOffshoreSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip posts when the vessel changes flag. */
export function isOffshoreSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip reports on for sanction screening. */
export function isOffshoreSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip validates after the broker amends the slip. */
export function isOffshoreSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip loads before it reaches the ledger. */
export function isOffshoreSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

