// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-endorsement - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreEndorsement } from './apac-offshore-endorsement.model';

export class ApacOffshoreEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<ApacOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", port_of_loading AS "portOfLoading" FROM qnm.apac_offshore_endorsement WHERE remarks = $1 ORDER BY offshore_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<ApacOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", port_of_loading AS "portOfLoading" FROM qnm.apac_offshore_endorsement WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ApacOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<ApacOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", port_of_loading AS "portOfLoading" FROM qnm.apac_offshore_endorsement WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Apac offshore endorsement reports on when the surveyor report arrives. */
export function isApacOffshoreEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reports on for the monthly bordereau. */
export function isApacOffshoreEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement loads before it reaches the ledger. */
export function isApacOffshoreEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reports on for the monthly bordereau. */
export function isApacOffshoreEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reverses before it reaches the ledger. */
export function isApacOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement enriches when the surveyor report arrives. */
export function isApacOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reverses ahead of the audit cut-off. */
export function isApacOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

