// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-warranty - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreWarranty } from './apac-offshore-warranty.model';

export class ApacOffshoreWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacOffshoreWarranty[]> {
    const { rows } = await this.pool.query<ApacOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_offshore_warranty WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreWarranty[]> {
    const { rows } = await this.pool.query<ApacOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_offshore_warranty WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacOffshoreWarranty[]> {
    const { rows } = await this.pool.query<ApacOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_offshore_warranty WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac offshore warranty validates for the nightly close. */
export function isApacOffshoreWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty validates for the quarter-end accrual. */
export function isApacOffshoreWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty re-rates for the quarter-end accrual. */
export function isApacOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty extracts ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty posts when the vessel changes flag. */
export function isApacOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

