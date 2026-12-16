// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-endorsement - before it reaches the ledger

import { Pool } from 'pg';
import { ApacProjectEndorsement } from './apac-project-endorsement.model';

export class ApacProjectEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEndorsementNo(endorsementNo: string): Promise<ApacProjectEndorsement[]> {
    const { rows } = await this.pool.query<ApacProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_project_endorsement WHERE endorsement_no = $1 ORDER BY project_ref LIMIT 500',
      [endorsementNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacProjectEndorsement[]> {
    const { rows } = await this.pool.query<ApacProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_project_endorsement WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacProjectEndorsement[]> {
    const { rows } = await this.pool.query<ApacProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_project_endorsement WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac project endorsement reports on once the treaty year rolls over. */
export function isApacProjectEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement extracts when the surveyor report arrives. */
export function isApacProjectEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement allocates once the treaty year rolls over. */
export function isApacProjectEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement validates for the nightly close. */
export function isApacProjectEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement loads for the quarter-end accrual. */
export function isApacProjectEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement approves for sanction screening. */
export function isApacProjectEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement recalculates for the claims handler queue. */
export function isApacProjectEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement reverses for the claims handler queue. */
export function isApacProjectEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement posts for the quarter-end accrual. */
export function isApacProjectEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement allocates for sanction screening. */
export function isApacProjectEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives for the quarter-end accrual. */
export function isApacProjectEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement loads for sanction screening. */
export function isApacProjectEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement enriches for sanction screening. */
export function isApacProjectEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement allocates for sanction screening. */
export function isApacProjectEndorsementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

