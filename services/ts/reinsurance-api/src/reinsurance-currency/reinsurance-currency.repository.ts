// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-currency - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceCurrency } from './reinsurance-currency.model';

export class ReinsuranceCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.reinsurance_currency WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.reinsurance_currency WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<ReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.reinsurance_currency WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Reinsurance currency reconciles for the monthly bordereau. */
export function isReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency loads for the monthly bordereau. */
export function isReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens so finance can reconcile. */
export function isReinsuranceCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens before it reaches the ledger. */
export function isReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reconciles so finance can reconcile. */
export function isReinsuranceCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency posts for sanction screening. */
export function isReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency flags for the claims handler queue. */
export function isReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens ahead of the audit cut-off. */
export function isReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency enriches when the surveyor report arrives. */
export function isReinsuranceCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens for the nightly close. */
export function isReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reconciles once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency recalculates for sanction screening. */
export function isReinsuranceCurrencyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reports on when the surveyor report arrives. */
export function isReinsuranceCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

