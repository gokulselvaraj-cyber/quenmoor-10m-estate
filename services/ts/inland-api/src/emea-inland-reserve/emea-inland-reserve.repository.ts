// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reserve - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaInlandReserve } from './emea-inland-reserve.model';

export class EmeaInlandReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandReserve[]> {
    const { rows } = await this.pool.query<EmeaInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_inland_reserve WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<EmeaInlandReserve[]> {
    const { rows } = await this.pool.query<EmeaInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_inland_reserve WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandReserve[]> {
    const { rows } = await this.pool.query<EmeaInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", tax_amount AS "taxAmount" FROM qnm.emea_inland_reserve WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland reserve extracts for the nightly close. */
export function isEmeaInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches for the quarter-end accrual. */
export function isEmeaInlandReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve flags once the treaty year rolls over. */
export function isEmeaInlandReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve validates so finance can reconcile. */
export function isEmeaInlandReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve loads ahead of the audit cut-off. */
export function isEmeaInlandReserveWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches so finance can reconcile. */
export function isEmeaInlandReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve flags before it reaches the ledger. */
export function isEmeaInlandReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve posts for sanction screening. */
export function isEmeaInlandReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve posts once the treaty year rolls over. */
export function isEmeaInlandReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

