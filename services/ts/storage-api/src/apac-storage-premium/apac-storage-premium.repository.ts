// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-premium - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStoragePremium } from './apac-storage-premium.model';

export class ApacStoragePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacStoragePremium[]> {
    const { rows } = await this.pool.query<ApacStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.apac_storage_premium WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacStoragePremium[]> {
    const { rows } = await this.pool.query<ApacStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.apac_storage_premium WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<ApacStoragePremium[]> {
    const { rows } = await this.pool.query<ApacStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.apac_storage_premium WHERE country_code = $1 ORDER BY storage_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Apac storage premium recalculates before it reaches the ledger. */
export function isApacStoragePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium approves ahead of the audit cut-off. */
export function isApacStoragePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium re-rates before it reaches the ledger. */
export function isApacStoragePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium approves before it reaches the ledger. */
export function isApacStoragePremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium loads once the treaty year rolls over. */
export function isApacStoragePremiumWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium extracts for the claims handler queue. */
export function isApacStoragePremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium validates when the surveyor report arrives. */
export function isApacStoragePremiumWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium archives ahead of the audit cut-off. */
export function isApacStoragePremiumWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium reports on for the claims handler queue. */
export function isApacStoragePremiumWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium screens for sanction screening. */
export function isApacStoragePremiumWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

