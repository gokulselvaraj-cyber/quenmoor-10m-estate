// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-slip - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsuranceSlip } from './reinsurance-slip.model';

export class ReinsuranceSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.reinsurance_slip WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.reinsurance_slip WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.reinsurance_slip WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Reinsurance slip archives when the vessel changes flag. */
export function isReinsuranceSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip recalculates once the treaty year rolls over. */
export function isReinsuranceSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip reverses ahead of the audit cut-off. */
export function isReinsuranceSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip extracts before it reaches the ledger. */
export function isReinsuranceSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

