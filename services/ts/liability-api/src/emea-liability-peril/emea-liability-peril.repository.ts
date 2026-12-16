// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-peril - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityPeril } from './emea-liability-peril.model';

export class EmeaLiabilityPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaLiabilityPeril[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_liability_peril WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaLiabilityPeril[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_liability_peril WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaLiabilityPeril[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_liability_peril WHERE contact_email = $1 ORDER BY liability_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea liability peril enriches for the claims handler queue. */
export function isEmeaLiabilityPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril validates when the vessel changes flag. */
export function isEmeaLiabilityPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril enriches when the surveyor report arrives. */
export function isEmeaLiabilityPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril validates for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril archives when the surveyor report arrives. */
export function isEmeaLiabilityPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril re-rates when the vessel changes flag. */
export function isEmeaLiabilityPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

