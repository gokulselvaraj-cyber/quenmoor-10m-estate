// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-voyage - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandVoyage } from './emea-inland-voyage.model';

export class EmeaInlandVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaInlandVoyage[]> {
    const { rows } = await this.pool.query<EmeaInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_voyage WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaInlandVoyage[]> {
    const { rows } = await this.pool.query<EmeaInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_voyage WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaInlandVoyage[]> {
    const { rows } = await this.pool.query<EmeaInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_voyage WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea inland voyage screens before it reaches the ledger. */
export function isEmeaInlandVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage screens once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage flags after the broker amends the slip. */
export function isEmeaInlandVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage extracts ahead of the audit cut-off. */
export function isEmeaInlandVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage recalculates once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

