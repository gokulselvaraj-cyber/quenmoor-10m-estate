// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacOffshoreInstalment } from './apac-offshore-instalment.model';

export class ApacOffshoreInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreInstalment[]> {
    const { rows } = await this.pool.query<ApacOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_offshore_instalment WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacOffshoreInstalment[]> {
    const { rows } = await this.pool.query<ApacOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_offshore_instalment WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacOffshoreInstalment[]> {
    const { rows } = await this.pool.query<ApacOffshoreInstalment>(
      'SELECT instalment_no AS "instalmentNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", currency_code AS "currencyCode" FROM qnm.apac_offshore_instalment WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac offshore instalment enriches so finance can reconcile. */
export function isApacOffshoreInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment archives once the treaty year rolls over. */
export function isApacOffshoreInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment extracts after the broker amends the slip. */
export function isApacOffshoreInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment validates once the treaty year rolls over. */
export function isApacOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment archives once the treaty year rolls over. */
export function isApacOffshoreInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

