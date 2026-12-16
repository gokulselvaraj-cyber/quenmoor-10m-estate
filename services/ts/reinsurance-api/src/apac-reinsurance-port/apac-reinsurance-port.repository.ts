// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-port - for the nightly close

import { Pool } from 'pg';
import { ApacReinsurancePort } from './apac-reinsurance-port.model';

export class ApacReinsurancePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacReinsurancePort[]> {
    const { rows } = await this.pool.query<ApacReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_reinsurance_port WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<ApacReinsurancePort[]> {
    const { rows } = await this.pool.query<ApacReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_reinsurance_port WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacReinsurancePort[]> {
    const { rows } = await this.pool.query<ApacReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_reinsurance_port WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac reinsurance port screens for the nightly close. */
export function isApacReinsurancePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port approves when the surveyor report arrives. */
export function isApacReinsurancePortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port allocates when the vessel changes flag. */
export function isApacReinsurancePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port archives ahead of the audit cut-off. */
export function isApacReinsurancePortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port loads once the treaty year rolls over. */
export function isApacReinsurancePortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port archives for the claims handler queue. */
export function isApacReinsurancePortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance port extracts for the monthly bordereau. */
export function isApacReinsurancePortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

