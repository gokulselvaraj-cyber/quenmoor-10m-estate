// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-settlement - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaReinsuranceSettlement } from './emea-reinsurance-settlement.model';

export class EmeaReinsuranceSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_settlement WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_settlement WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaReinsuranceSettlement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSettlement>(
      'SELECT settlement_no AS "settlementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_settlement WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea reinsurance settlement flags for sanction screening. */
export function isEmeaReinsuranceSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement screens ahead of the audit cut-off. */
export function isEmeaReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement allocates for the nightly close. */
export function isEmeaReinsuranceSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement recalculates for sanction screening. */
export function isEmeaReinsuranceSettlementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement extracts for the claims handler queue. */
export function isEmeaReinsuranceSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement screens for the claims handler queue. */
export function isEmeaReinsuranceSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement validates for the claims handler queue. */
export function isEmeaReinsuranceSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceSettlementWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement approves after the broker amends the slip. */
export function isEmeaReinsuranceSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement reports on for the nightly close. */
export function isEmeaReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

