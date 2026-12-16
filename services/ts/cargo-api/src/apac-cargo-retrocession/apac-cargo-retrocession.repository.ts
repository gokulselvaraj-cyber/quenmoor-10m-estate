// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-retrocession - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacCargoRetrocession } from './apac-cargo-retrocession.model';

export class ApacCargoRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacCargoRetrocession[]> {
    const { rows } = await this.pool.query<ApacCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.apac_cargo_retrocession WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoRetrocession[]> {
    const { rows } = await this.pool.query<ApacCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.apac_cargo_retrocession WHERE country_code = $1 ORDER BY cargo_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacCargoRetrocession[]> {
    const { rows } = await this.pool.query<ApacCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", container_count AS "containerCount" FROM qnm.apac_cargo_retrocession WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac cargo retrocession posts when the surveyor report arrives. */
export function isApacCargoRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession allocates once the treaty year rolls over. */
export function isApacCargoRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo retrocession extracts ahead of the audit cut-off. */
export function isApacCargoRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

