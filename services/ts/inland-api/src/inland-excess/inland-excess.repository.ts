// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-excess - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandExcess } from './inland-excess.model';

export class InlandExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<InlandExcess[]> {
    const { rows } = await this.pool.query<InlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.inland_excess WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandExcess[]> {
    const { rows } = await this.pool.query<InlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.inland_excess WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<InlandExcess[]> {
    const { rows } = await this.pool.query<InlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.inland_excess WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Inland excess archives for the claims handler queue. */
export function isInlandExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess reports on for the claims handler queue. */
export function isInlandExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess recalculates ahead of the audit cut-off. */
export function isInlandExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess loads once the treaty year rolls over. */
export function isInlandExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess extracts so finance can reconcile. */
export function isInlandExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess reconciles for the claims handler queue. */
export function isInlandExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess recalculates for sanction screening. */
export function isInlandExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess reconciles so finance can reconcile. */
export function isInlandExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess loads so finance can reconcile. */
export function isInlandExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess flags for the quarter-end accrual. */
export function isInlandExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess posts so finance can reconcile. */
export function isInlandExcessWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland excess approves ahead of the audit cut-off. */
export function isInlandExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland excess approves for the nightly close. */
export function isInlandExcessWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

