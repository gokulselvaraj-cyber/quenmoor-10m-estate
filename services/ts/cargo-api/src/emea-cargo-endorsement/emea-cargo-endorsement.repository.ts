// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-endorsement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaCargoEndorsement } from './emea-cargo-endorsement.model';

export class EmeaCargoEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaCargoEndorsement[]> {
    const { rows } = await this.pool.query<EmeaCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", contact_email AS "contactEmail" FROM qnm.emea_cargo_endorsement WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoEndorsement[]> {
    const { rows } = await this.pool.query<EmeaCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", contact_email AS "contactEmail" FROM qnm.emea_cargo_endorsement WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaCargoEndorsement[]> {
    const { rows } = await this.pool.query<EmeaCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", contact_email AS "contactEmail" FROM qnm.emea_cargo_endorsement WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea cargo endorsement enriches for the claims handler queue. */
export function isEmeaCargoEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement enriches when the vessel changes flag. */
export function isEmeaCargoEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement validates before it reaches the ledger. */
export function isEmeaCargoEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement loads for the quarter-end accrual. */
export function isEmeaCargoEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement recalculates after the broker amends the slip. */
export function isEmeaCargoEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement archives before it reaches the ledger. */
export function isEmeaCargoEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement extracts before it reaches the ledger. */
export function isEmeaCargoEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement re-rates before it reaches the ledger. */
export function isEmeaCargoEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement validates for the nightly close. */
export function isEmeaCargoEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement archives for the monthly bordereau. */
export function isEmeaCargoEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement allocates when the surveyor report arrives. */
export function isEmeaCargoEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

