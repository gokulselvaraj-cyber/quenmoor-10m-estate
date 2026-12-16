// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-quote - for sanction screening

import { Pool } from 'pg';
import { ProjectQuote } from './project-quote.model';

export class ProjectQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ProjectQuote[]> {
    const { rows } = await this.pool.query<ProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.project_quote WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ProjectQuote[]> {
    const { rows } = await this.pool.query<ProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.project_quote WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectQuote[]> {
    const { rows } = await this.pool.query<ProjectQuote>(
      'SELECT quote_no AS "quoteNo", project_ref AS "projectRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.project_quote WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Project quote loads for sanction screening. */
export function isProjectQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project quote reverses for the monthly bordereau. */
export function isProjectQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote posts for the claims handler queue. */
export function isProjectQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote recalculates for the quarter-end accrual. */
export function isProjectQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote archives once the treaty year rolls over. */
export function isProjectQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project quote loads after the broker amends the slip. */
export function isProjectQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote posts ahead of the audit cut-off. */
export function isProjectQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project quote extracts for the monthly bordereau. */
export function isProjectQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project quote allocates for the claims handler queue. */
export function isProjectQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project quote extracts once the treaty year rolls over. */
export function isProjectQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

