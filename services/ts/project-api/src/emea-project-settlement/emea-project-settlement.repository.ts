// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-settlement - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectSettlement } from './emea-project-settlement.model';

export class EmeaProjectSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectSettlement[]> {
    const { rows } = await this.pool.query<EmeaProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.emea_project_settlement WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaProjectSettlement[]> {
    const { rows } = await this.pool.query<EmeaProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.emea_project_settlement WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaProjectSettlement[]> {
    const { rows } = await this.pool.query<EmeaProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.emea_project_settlement WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea project settlement re-rates once the treaty year rolls over. */
export function isEmeaProjectSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement re-rates for the monthly bordereau. */
export function isEmeaProjectSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement extracts when the vessel changes flag. */
export function isEmeaProjectSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement approves so finance can reconcile. */
export function isEmeaProjectSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement flags for the nightly close. */
export function isEmeaProjectSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement archives for the claims handler queue. */
export function isEmeaProjectSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

