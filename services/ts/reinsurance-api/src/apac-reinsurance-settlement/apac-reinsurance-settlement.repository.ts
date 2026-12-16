// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-settlement - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceSettlement } from './apac-reinsurance-settlement.model';

export class ApacReinsuranceSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.apac_reinsurance_settlement WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.apac_reinsurance_settlement WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.apac_reinsurance_settlement WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac reinsurance settlement reverses ahead of the audit cut-off. */
export function isApacReinsuranceSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement reports on for the claims handler queue. */
export function isApacReinsuranceSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement approves ahead of the audit cut-off. */
export function isApacReinsuranceSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

