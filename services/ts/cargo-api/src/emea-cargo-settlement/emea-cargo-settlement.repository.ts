// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-settlement - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoSettlement } from './emea-cargo-settlement.model';

export class EmeaCargoSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementNo(settlementNo: string): Promise<EmeaCargoSettlement[]> {
    const { rows } = await this.pool.query<EmeaCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_cargo_settlement WHERE settlement_no = $1 ORDER BY cargo_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoSettlement[]> {
    const { rows } = await this.pool.query<EmeaCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_cargo_settlement WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaCargoSettlement[]> {
    const { rows } = await this.pool.query<EmeaCargoSettlement>(
      'SELECT settlement_no AS "settlementNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_cargo_settlement WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea cargo settlement allocates when the surveyor report arrives. */
export function isEmeaCargoSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement approves for the nightly close. */
export function isEmeaCargoSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement recalculates after the broker amends the slip. */
export function isEmeaCargoSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement approves for the quarter-end accrual. */
export function isEmeaCargoSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement recalculates before it reaches the ledger. */
export function isEmeaCargoSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement enriches so finance can reconcile. */
export function isEmeaCargoSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement flags ahead of the audit cut-off. */
export function isEmeaCargoSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

