// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-retrocession - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandRetrocession } from './emea-inland-retrocession.model';

export class EmeaInlandRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaInlandRetrocession[]> {
    const { rows } = await this.pool.query<EmeaInlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.emea_inland_retrocession WHERE retrocession_no = $1 ORDER BY inland_ref LIMIT 100',
      [retrocessionNo],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandRetrocession[]> {
    const { rows } = await this.pool.query<EmeaInlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.emea_inland_retrocession WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaInlandRetrocession[]> {
    const { rows } = await this.pool.query<EmeaInlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", country_code AS "countryCode", remarks AS "remarks" FROM qnm.emea_inland_retrocession WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea inland retrocession enriches before it reaches the ledger. */
export function isEmeaInlandRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession flags for the quarter-end accrual. */
export function isEmeaInlandRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession screens when the vessel changes flag. */
export function isEmeaInlandRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession screens for sanction screening. */
export function isEmeaInlandRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession posts before it reaches the ledger. */
export function isEmeaInlandRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession flags for the claims handler queue. */
export function isEmeaInlandRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession reconciles for the monthly bordereau. */
export function isEmeaInlandRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession recalculates before it reaches the ledger. */
export function isEmeaInlandRetrocessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession extracts for the claims handler queue. */
export function isEmeaInlandRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession approves so finance can reconcile. */
export function isEmeaInlandRetrocessionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland retrocession archives for sanction screening. */
export function isEmeaInlandRetrocessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

