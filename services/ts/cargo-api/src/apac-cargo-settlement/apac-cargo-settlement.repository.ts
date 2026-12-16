// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-settlement - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacCargoSettlement } from './apac-cargo-settlement.model';

export class ApacCargoSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoSettlement[]> {
    const { rows } = await this.pool.query<ApacCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.apac_cargo_settlement WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacCargoSettlement[]> {
    const { rows } = await this.pool.query<ApacCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.apac_cargo_settlement WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacCargoSettlement[]> {
    const { rows } = await this.pool.query<ApacCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.apac_cargo_settlement WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac cargo settlement approves so finance can reconcile. */
export function isApacCargoSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement allocates when the vessel changes flag. */
export function isApacCargoSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement re-rates when the surveyor report arrives. */
export function isApacCargoSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement validates once the treaty year rolls over. */
export function isApacCargoSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

