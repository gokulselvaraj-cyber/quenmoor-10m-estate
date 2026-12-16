// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-referral - when the vessel changes flag

import { Pool } from 'pg';
import { CargoReferral } from './cargo-referral.model';

export class CargoReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<CargoReferral[]> {
    const { rows } = await this.pool.query<CargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", priority AS "priority", remarks AS "remarks" FROM qnm.cargo_referral WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<CargoReferral[]> {
    const { rows } = await this.pool.query<CargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", priority AS "priority", remarks AS "remarks" FROM qnm.cargo_referral WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<CargoReferral[]> {
    const { rows } = await this.pool.query<CargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", priority AS "priority", remarks AS "remarks" FROM qnm.cargo_referral WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Cargo referral validates for the claims handler queue. */
export function isCargoReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral extracts for the quarter-end accrual. */
export function isCargoReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral allocates before it reaches the ledger. */
export function isCargoReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral re-rates so finance can reconcile. */
export function isCargoReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral reconciles when the vessel changes flag. */
export function isCargoReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral extracts for the claims handler queue. */
export function isCargoReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral loads ahead of the audit cut-off. */
export function isCargoReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral approves when the vessel changes flag. */
export function isCargoReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral reverses for the monthly bordereau. */
export function isCargoReferralWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral enriches for the quarter-end accrual. */
export function isCargoReferralWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral reconciles after the broker amends the slip. */
export function isCargoReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

