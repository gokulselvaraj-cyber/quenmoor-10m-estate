// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-insured - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaOffshoreInsured } from './emea-offshore-insured.model';

export class EmeaOffshoreInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaOffshoreInsured[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_offshore_insured WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaOffshoreInsured[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_offshore_insured WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaOffshoreInsured[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_offshore_insured WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea offshore insured validates before it reaches the ledger. */
export function isEmeaOffshoreInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore insured extracts ahead of the audit cut-off. */
export function isEmeaOffshoreInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured archives ahead of the audit cut-off. */
export function isEmeaOffshoreInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore insured allocates for the claims handler queue. */
export function isEmeaOffshoreInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured approves when the vessel changes flag. */
export function isEmeaOffshoreInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

