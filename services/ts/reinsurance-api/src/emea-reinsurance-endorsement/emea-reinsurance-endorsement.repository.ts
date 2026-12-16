// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-endorsement - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaReinsuranceEndorsement } from './emea-reinsurance-endorsement.model';

export class EmeaReinsuranceEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_endorsement WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_endorsement WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", cargo_class AS "cargoClass" FROM qnm.emea_reinsurance_endorsement WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea reinsurance endorsement loads when the vessel changes flag. */
export function isEmeaReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement extracts for the claims handler queue. */
export function isEmeaReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement archives for sanction screening. */
export function isEmeaReinsuranceEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement loads when the vessel changes flag. */
export function isEmeaReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement re-rates when the vessel changes flag. */
export function isEmeaReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement enriches before it reaches the ledger. */
export function isEmeaReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement reconciles before it reaches the ledger. */
export function isEmeaReinsuranceEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement allocates before it reaches the ledger. */
export function isEmeaReinsuranceEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement archives when the surveyor report arrives. */
export function isEmeaReinsuranceEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

