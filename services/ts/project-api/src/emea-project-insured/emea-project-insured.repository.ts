// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-insured - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaProjectInsured } from './emea-project-insured.model';

export class EmeaProjectInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<EmeaProjectInsured[]> {
    const { rows } = await this.pool.query<EmeaProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.emea_project_insured WHERE insured_no = $1 ORDER BY project_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectInsured[]> {
    const { rows } = await this.pool.query<EmeaProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.emea_project_insured WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaProjectInsured[]> {
    const { rows } = await this.pool.query<EmeaProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", created_by AS "createdBy" FROM qnm.emea_project_insured WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea project insured reports on once the treaty year rolls over. */
export function isEmeaProjectInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured re-rates so finance can reconcile. */
export function isEmeaProjectInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured posts when the vessel changes flag. */
export function isEmeaProjectInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured approves once the treaty year rolls over. */
export function isEmeaProjectInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

