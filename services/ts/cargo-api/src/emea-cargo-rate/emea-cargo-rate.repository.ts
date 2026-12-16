// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-rate - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoRate } from './emea-cargo-rate.model';

export class EmeaCargoRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRateNo(rateNo: string): Promise<EmeaCargoRate[]> {
    const { rows } = await this.pool.query<EmeaCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_cargo_rate WHERE rate_no = $1 ORDER BY cargo_ref LIMIT 100',
      [rateNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaCargoRate[]> {
    const { rows } = await this.pool.query<EmeaCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_cargo_rate WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<EmeaCargoRate[]> {
    const { rows } = await this.pool.query<EmeaCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_cargo_rate WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea cargo rate enriches when the vessel changes flag. */
export function isEmeaCargoRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate validates for the quarter-end accrual. */
export function isEmeaCargoRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate archives for the quarter-end accrual. */
export function isEmeaCargoRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate screens for the monthly bordereau. */
export function isEmeaCargoRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate extracts for the nightly close. */
export function isEmeaCargoRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate re-rates when the vessel changes flag. */
export function isEmeaCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate allocates for the monthly bordereau. */
export function isEmeaCargoRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reverses when the vessel changes flag. */
export function isEmeaCargoRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate posts for the quarter-end accrual. */
export function isEmeaCargoRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo rate extracts before it reaches the ledger. */
export function isEmeaCargoRateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

