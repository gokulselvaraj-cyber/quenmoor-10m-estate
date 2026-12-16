// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-currency - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaProjectCurrency } from './emea-project-currency.model';

export class EmeaProjectCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<EmeaProjectCurrency[]> {
    const { rows } = await this.pool.query<EmeaProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_project_currency WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaProjectCurrency[]> {
    const { rows } = await this.pool.query<EmeaProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_project_currency WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaProjectCurrency[]> {
    const { rows } = await this.pool.query<EmeaProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_project_currency WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea project currency flags before it reaches the ledger. */
export function isEmeaProjectCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency screens for the monthly bordereau. */
export function isEmeaProjectCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency reverses so finance can reconcile. */
export function isEmeaProjectCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project currency approves ahead of the audit cut-off. */
export function isEmeaProjectCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project currency reports on when the surveyor report arrives. */
export function isEmeaProjectCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

