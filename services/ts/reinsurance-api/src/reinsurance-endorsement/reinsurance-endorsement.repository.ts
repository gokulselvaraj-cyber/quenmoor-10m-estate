// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-endorsement - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceEndorsement } from './reinsurance-endorsement.model';

export class ReinsuranceEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEndorsementNo(endorsementNo: string): Promise<ReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.reinsurance_endorsement WHERE endorsement_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [endorsementNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.reinsurance_endorsement WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ReinsuranceEndorsement[]> {
    const { rows } = await this.pool.query<ReinsuranceEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.reinsurance_endorsement WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Reinsurance endorsement extracts ahead of the audit cut-off. */
export function isReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement posts for the nightly close. */
export function isReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement allocates for the monthly bordereau. */
export function isReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement extracts ahead of the audit cut-off. */
export function isReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reports on when the surveyor report arrives. */
export function isReinsuranceEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement re-rates when the vessel changes flag. */
export function isReinsuranceEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement allocates so finance can reconcile. */
export function isReinsuranceEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement re-rates ahead of the audit cut-off. */
export function isReinsuranceEndorsementWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reconciles once the treaty year rolls over. */
export function isReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

