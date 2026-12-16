// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-retrocession - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacOffshoreRetrocession } from './apac-offshore-retrocession.model';

export class ApacOffshoreRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<ApacOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.apac_offshore_retrocession WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<ApacOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.apac_offshore_retrocession WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<ApacOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.apac_offshore_retrocession WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac offshore retrocession posts for the nightly close. */
export function isApacOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession enriches after the broker amends the slip. */
export function isApacOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession validates when the vessel changes flag. */
export function isApacOffshoreRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reverses for the claims handler queue. */
export function isApacOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reconciles when the vessel changes flag. */
export function isApacOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession loads for the monthly bordereau. */
export function isApacOffshoreRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession extracts for the nightly close. */
export function isApacOffshoreRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reports on after the broker amends the slip. */
export function isApacOffshoreRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession posts when the surveyor report arrives. */
export function isApacOffshoreRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession re-rates so finance can reconcile. */
export function isApacOffshoreRetrocessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reports on for the quarter-end accrual. */
export function isApacOffshoreRetrocessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives once the treaty year rolls over. */
export function isApacOffshoreRetrocessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

