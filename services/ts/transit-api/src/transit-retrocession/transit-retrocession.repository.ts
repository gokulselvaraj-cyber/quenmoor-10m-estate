// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-retrocession - for the monthly bordereau

import { Pool } from 'pg';
import { TransitRetrocession } from './transit-retrocession.model';

export class TransitRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<TransitRetrocession[]> {
    const { rows } = await this.pool.query<TransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", expiry_date AS "expiryDate" FROM qnm.transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<TransitRetrocession[]> {
    const { rows } = await this.pool.query<TransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", expiry_date AS "expiryDate" FROM qnm.transit_retrocession WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<TransitRetrocession[]> {
    const { rows } = await this.pool.query<TransitRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", expiry_date AS "expiryDate" FROM qnm.transit_retrocession WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Transit retrocession reports on for the claims handler queue. */
export function isTransitRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession recalculates after the broker amends the slip. */
export function isTransitRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession approves when the vessel changes flag. */
export function isTransitRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession reconciles for the claims handler queue. */
export function isTransitRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

