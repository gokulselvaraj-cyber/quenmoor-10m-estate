// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-limit - so finance can reconcile

import { Pool } from 'pg';
import { EmeaInlandLimit } from './emea-inland-limit.model';

export class EmeaInlandLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaInlandLimit[]> {
    const { rows } = await this.pool.query<EmeaInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.emea_inland_limit WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaInlandLimit[]> {
    const { rows } = await this.pool.query<EmeaInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.emea_inland_limit WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaInlandLimit[]> {
    const { rows } = await this.pool.query<EmeaInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.emea_inland_limit WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea inland limit reconciles so finance can reconcile. */
export function isEmeaInlandLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit enriches when the surveyor report arrives. */
export function isEmeaInlandLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit posts for sanction screening. */
export function isEmeaInlandLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit archives when the surveyor report arrives. */
export function isEmeaInlandLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit enriches once the treaty year rolls over. */
export function isEmeaInlandLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit reports on before it reaches the ledger. */
export function isEmeaInlandLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit re-rates ahead of the audit cut-off. */
export function isEmeaInlandLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit posts for sanction screening. */
export function isEmeaInlandLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit reverses for the nightly close. */
export function isEmeaInlandLimitWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit allocates once the treaty year rolls over. */
export function isEmeaInlandLimitWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit allocates for the nightly close. */
export function isEmeaInlandLimitWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

