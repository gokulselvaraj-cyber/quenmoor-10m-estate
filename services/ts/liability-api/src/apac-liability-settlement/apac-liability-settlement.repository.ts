// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-settlement - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilitySettlement } from './apac-liability-settlement.model';

export class ApacLiabilitySettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacLiabilitySettlement[]> {
    const { rows } = await this.pool.query<ApacLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_liability_settlement WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySettlementNo(settlementNo: string): Promise<ApacLiabilitySettlement[]> {
    const { rows } = await this.pool.query<ApacLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_liability_settlement WHERE settlement_no = $1 ORDER BY liability_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacLiabilitySettlement[]> {
    const { rows } = await this.pool.query<ApacLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_liability_settlement WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac liability settlement enriches so finance can reconcile. */
export function isApacLiabilitySettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement allocates so finance can reconcile. */
export function isApacLiabilitySettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement validates so finance can reconcile. */
export function isApacLiabilitySettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reconciles for the quarter-end accrual. */
export function isApacLiabilitySettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement allocates before it reaches the ledger. */
export function isApacLiabilitySettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement flags after the broker amends the slip. */
export function isApacLiabilitySettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement extracts for the quarter-end accrual. */
export function isApacLiabilitySettlementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reconciles for the claims handler queue. */
export function isApacLiabilitySettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reconciles for the monthly bordereau. */
export function isApacLiabilitySettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement screens for the nightly close. */
export function isApacLiabilitySettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reverses so finance can reconcile. */
export function isApacLiabilitySettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reconciles so finance can reconcile. */
export function isApacLiabilitySettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

