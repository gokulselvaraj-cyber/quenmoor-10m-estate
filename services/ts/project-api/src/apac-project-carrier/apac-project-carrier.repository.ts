// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-carrier - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectCarrier } from './apac-project-carrier.model';

export class ApacProjectCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCarrierNo(carrierNo: string): Promise<ApacProjectCarrier[]> {
    const { rows } = await this.pool.query<ApacProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.apac_project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacProjectCarrier[]> {
    const { rows } = await this.pool.query<ApacProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.apac_project_carrier WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacProjectCarrier[]> {
    const { rows } = await this.pool.query<ApacProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.apac_project_carrier WHERE priority = $1 ORDER BY project_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac project carrier enriches after the broker amends the slip. */
export function isApacProjectCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project carrier validates for sanction screening. */
export function isApacProjectCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project carrier screens for the nightly close. */
export function isApacProjectCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project carrier enriches for the quarter-end accrual. */
export function isApacProjectCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

