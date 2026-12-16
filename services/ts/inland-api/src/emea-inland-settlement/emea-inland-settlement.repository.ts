// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-settlement - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaInlandSettlement } from './emea-inland-settlement.model';

export class EmeaInlandSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaInlandSettlement[]> {
    const { rows } = await this.pool.query<EmeaInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", gross_amount AS "grossAmount" FROM qnm.emea_inland_settlement WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaInlandSettlement[]> {
    const { rows } = await this.pool.query<EmeaInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", gross_amount AS "grossAmount" FROM qnm.emea_inland_settlement WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaInlandSettlement[]> {
    const { rows } = await this.pool.query<EmeaInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", gross_amount AS "grossAmount" FROM qnm.emea_inland_settlement WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea inland settlement posts when the vessel changes flag. */
export function isEmeaInlandSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement posts when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement approves after the broker amends the slip. */
export function isEmeaInlandSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement archives so finance can reconcile. */
export function isEmeaInlandSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement recalculates so finance can reconcile. */
export function isEmeaInlandSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement screens so finance can reconcile. */
export function isEmeaInlandSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement validates when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement reconciles after the broker amends the slip. */
export function isEmeaInlandSettlementWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

