// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-slip - for sanction screening

import { Pool } from 'pg';
import { ApacReinsuranceSlip } from './apac-reinsurance-slip.model';

export class ApacReinsuranceSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.apac_reinsurance_slip WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.apac_reinsurance_slip WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<ApacReinsuranceSlip[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSlip>(
      'SELECT slip_no AS "slipNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.apac_reinsurance_slip WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac reinsurance slip reverses ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip screens for sanction screening. */
export function isApacReinsuranceSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reports on for the monthly bordereau. */
export function isApacReinsuranceSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip screens ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip flags once the treaty year rolls over. */
export function isApacReinsuranceSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip re-rates for the claims handler queue. */
export function isApacReinsuranceSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip recalculates for the monthly bordereau. */
export function isApacReinsuranceSlipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip flags once the treaty year rolls over. */
export function isApacReinsuranceSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

