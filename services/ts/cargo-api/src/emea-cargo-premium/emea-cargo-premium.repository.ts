// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-premium - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaCargoPremium } from './emea-cargo-premium.model';

export class EmeaCargoPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoPremium[]> {
    const { rows } = await this.pool.query<EmeaCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.emea_cargo_premium WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaCargoPremium[]> {
    const { rows } = await this.pool.query<EmeaCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.emea_cargo_premium WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaCargoPremium[]> {
    const { rows } = await this.pool.query<EmeaCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.emea_cargo_premium WHERE country_code = $1 ORDER BY cargo_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea cargo premium recalculates once the treaty year rolls over. */
export function isEmeaCargoPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates for the nightly close. */
export function isEmeaCargoPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium re-rates after the broker amends the slip. */
export function isEmeaCargoPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates ahead of the audit cut-off. */
export function isEmeaCargoPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo premium screens for sanction screening. */
export function isEmeaCargoPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium allocates ahead of the audit cut-off. */
export function isEmeaCargoPremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium loads for sanction screening. */
export function isEmeaCargoPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo premium recalculates for the quarter-end accrual. */
export function isEmeaCargoPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium reports on for the nightly close. */
export function isEmeaCargoPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium reconciles ahead of the audit cut-off. */
export function isEmeaCargoPremiumWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

