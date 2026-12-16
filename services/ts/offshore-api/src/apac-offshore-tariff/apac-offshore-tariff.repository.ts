// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-tariff - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacOffshoreTariff } from './apac-offshore-tariff.model';

export class ApacOffshoreTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacOffshoreTariff[]> {
    const { rows } = await this.pool.query<ApacOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", remarks AS "remarks", status_code AS "statusCode" FROM qnm.apac_offshore_tariff WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacOffshoreTariff[]> {
    const { rows } = await this.pool.query<ApacOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", remarks AS "remarks", status_code AS "statusCode" FROM qnm.apac_offshore_tariff WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreTariff[]> {
    const { rows } = await this.pool.query<ApacOffshoreTariff>(
      'SELECT tariff_no AS "tariffNo", offshore_ref AS "offshoreRef", remarks AS "remarks", status_code AS "statusCode" FROM qnm.apac_offshore_tariff WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Apac offshore tariff approves when the surveyor report arrives. */
export function isApacOffshoreTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff archives after the broker amends the slip. */
export function isApacOffshoreTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff re-rates for the quarter-end accrual. */
export function isApacOffshoreTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

