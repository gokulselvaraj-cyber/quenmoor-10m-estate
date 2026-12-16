// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - before it reaches the ledger

import { Pool } from 'pg';
import { ApacReinsuranceEndorsement } from './apac-reinsurance-endorsement.model';

export class ApacReinsuranceEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", net_amount AS "netAmount" FROM qnm.apac_reinsurance_endorsement WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", net_amount AS "netAmount" FROM qnm.apac_reinsurance_endorsement WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", net_amount AS "netAmount" FROM qnm.apac_reinsurance_endorsement WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac reinsurance endorsement approves so finance can reconcile. */
export function isApacReinsuranceEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement validates for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement allocates for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement enriches after the broker amends the slip. */
export function isApacReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement re-rates when the surveyor report arrives. */
export function isApacReinsuranceEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement reconciles ahead of the audit cut-off. */
export function isApacReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

