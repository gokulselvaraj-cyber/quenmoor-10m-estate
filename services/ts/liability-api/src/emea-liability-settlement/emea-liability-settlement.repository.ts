// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-settlement - for the nightly close

import { Pool } from 'pg';
import { EmeaLiabilitySettlement } from './emea-liability-settlement.model';

export class EmeaLiabilitySettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementNo(settlementNo: string): Promise<EmeaLiabilitySettlement[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", quantity AS "quantity", rate_pct AS "ratePct" FROM qnm.emea_liability_settlement WHERE settlement_no = $1 ORDER BY liability_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilitySettlement[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", quantity AS "quantity", rate_pct AS "ratePct" FROM qnm.emea_liability_settlement WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaLiabilitySettlement[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySettlement>(
      'SELECT settlement_no AS "settlementNo", liability_ref AS "liabilityRef", quantity AS "quantity", rate_pct AS "ratePct" FROM qnm.emea_liability_settlement WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea liability settlement reports on ahead of the audit cut-off. */
export function isEmeaLiabilitySettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement archives for the nightly close. */
export function isEmeaLiabilitySettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reverses for the claims handler queue. */
export function isEmeaLiabilitySettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement flags for sanction screening. */
export function isEmeaLiabilitySettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement archives after the broker amends the slip. */
export function isEmeaLiabilitySettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement enriches before it reaches the ledger. */
export function isEmeaLiabilitySettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement flags before it reaches the ledger. */
export function isEmeaLiabilitySettlementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reverses when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reverses for the monthly bordereau. */
export function isEmeaLiabilitySettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

