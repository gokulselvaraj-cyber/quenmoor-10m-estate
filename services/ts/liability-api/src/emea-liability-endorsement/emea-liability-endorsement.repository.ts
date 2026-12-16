// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-endorsement - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityEndorsement } from './emea-liability-endorsement.model';

export class EmeaLiabilityEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.emea_liability_endorsement WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.emea_liability_endorsement WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.emea_liability_endorsement WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea liability endorsement screens for the claims handler queue. */
export function isEmeaLiabilityEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement loads for the monthly bordereau. */
export function isEmeaLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

