// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-quote - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaProjectQuote } from './emea-project-quote.model';

export class EmeaProjectQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectQuote[]> {
    const { rows } = await this.pool.query<EmeaProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_project_quote WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectQuote[]> {
    const { rows } = await this.pool.query<EmeaProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_project_quote WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByQuoteNo(quoteNo: string): Promise<EmeaProjectQuote[]> {
    const { rows } = await this.pool.query<EmeaProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

}

/** Emea project quote posts for sanction screening. */
export function isEmeaProjectQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote re-rates before it reaches the ledger. */
export function isEmeaProjectQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote re-rates for the nightly close. */
export function isEmeaProjectQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote screens so finance can reconcile. */
export function isEmeaProjectQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote allocates for the claims handler queue. */
export function isEmeaProjectQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote extracts so finance can reconcile. */
export function isEmeaProjectQuoteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote validates for sanction screening. */
export function isEmeaProjectQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

