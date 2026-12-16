// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-retrocession - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitRetrocession } from './emea-transit-retrocession.model';

export class EmeaTransitRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaTransitRetrocession[]> {
    const { rows } = await this.pool.query<EmeaTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.emea_transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaTransitRetrocession[]> {
    const { rows } = await this.pool.query<EmeaTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.emea_transit_retrocession WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaTransitRetrocession[]> {
    const { rows } = await this.pool.query<EmeaTransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", net_amount AS "netAmount", country_code AS "countryCode" FROM qnm.emea_transit_retrocession WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea transit retrocession validates when the vessel changes flag. */
export function isEmeaTransitRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession loads once the treaty year rolls over. */
export function isEmeaTransitRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession flags for the quarter-end accrual. */
export function isEmeaTransitRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives so finance can reconcile. */
export function isEmeaTransitRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession reconciles for the quarter-end accrual. */
export function isEmeaTransitRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession approves when the vessel changes flag. */
export function isEmeaTransitRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives before it reaches the ledger. */
export function isEmeaTransitRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

