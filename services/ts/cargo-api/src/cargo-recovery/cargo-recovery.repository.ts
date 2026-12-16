// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-recovery - when the vessel changes flag

import { Pool } from 'pg';
import { CargoRecovery } from './cargo-recovery.model';

export class CargoRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<CargoRecovery[]> {
    const { rows } = await this.pool.query<CargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.cargo_recovery WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<CargoRecovery[]> {
    const { rows } = await this.pool.query<CargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.cargo_recovery WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<CargoRecovery[]> {
    const { rows } = await this.pool.query<CargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.cargo_recovery WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Cargo recovery re-rates for the quarter-end accrual. */
export function isCargoRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo recovery validates for the claims handler queue. */
export function isCargoRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo recovery reconciles for the monthly bordereau. */
export function isCargoRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

