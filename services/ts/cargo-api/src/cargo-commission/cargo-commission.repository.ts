// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-commission - so finance can reconcile

import { Pool } from 'pg';
import { CargoCommission } from './cargo-commission.model';

export class CargoCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<CargoCommission[]> {
    const { rows } = await this.pool.query<CargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.cargo_commission WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<CargoCommission[]> {
    const { rows } = await this.pool.query<CargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.cargo_commission WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<CargoCommission[]> {
    const { rows } = await this.pool.query<CargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", expiry_date AS "expiryDate" FROM qnm.cargo_commission WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Cargo commission extracts when the vessel changes flag. */
export function isCargoCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission reconciles for the monthly bordereau. */
export function isCargoCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo commission approves for the claims handler queue. */
export function isCargoCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission validates before it reaches the ledger. */
export function isCargoCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission recalculates after the broker amends the slip. */
export function isCargoCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo commission recalculates after the broker amends the slip. */
export function isCargoCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

