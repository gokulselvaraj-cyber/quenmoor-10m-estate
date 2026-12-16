// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-hold - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaInlandHold } from './emea-inland-hold.model';

export class EmeaInlandHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandHold[]> {
    const { rows } = await this.pool.query<EmeaInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", remarks AS "remarks" FROM qnm.emea_inland_hold WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaInlandHold[]> {
    const { rows } = await this.pool.query<EmeaInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", remarks AS "remarks" FROM qnm.emea_inland_hold WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaInlandHold[]> {
    const { rows } = await this.pool.query<EmeaInlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", remarks AS "remarks" FROM qnm.emea_inland_hold WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea inland hold reports on before it reaches the ledger. */
export function isEmeaInlandHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold reports on before it reaches the ledger. */
export function isEmeaInlandHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold reports on for the claims handler queue. */
export function isEmeaInlandHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold flags after the broker amends the slip. */
export function isEmeaInlandHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold allocates ahead of the audit cut-off. */
export function isEmeaInlandHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold recalculates once the treaty year rolls over. */
export function isEmeaInlandHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold screens when the vessel changes flag. */
export function isEmeaInlandHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold posts ahead of the audit cut-off. */
export function isEmeaInlandHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold reverses for the claims handler queue. */
export function isEmeaInlandHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold posts once the treaty year rolls over. */
export function isEmeaInlandHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

