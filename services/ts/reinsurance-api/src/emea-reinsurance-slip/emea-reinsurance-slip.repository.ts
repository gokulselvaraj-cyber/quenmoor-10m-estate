// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-slip - so finance can reconcile

import { Pool } from 'pg';
import { EmeaReinsuranceSlip } from './emea-reinsurance-slip.model';

export class EmeaReinsuranceSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaReinsuranceSlip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_reinsurance_slip WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceSlip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_reinsurance_slip WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaReinsuranceSlip[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_reinsurance_slip WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea reinsurance slip allocates when the surveyor report arrives. */
export function isEmeaReinsuranceSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip reconciles for sanction screening. */
export function isEmeaReinsuranceSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip posts before it reaches the ledger. */
export function isEmeaReinsuranceSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

