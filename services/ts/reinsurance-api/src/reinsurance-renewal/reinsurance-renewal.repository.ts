// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-renewal - when the surveyor report arrives

import { Pool } from 'pg';
import { ReinsuranceRenewal } from './reinsurance-renewal.model';

export class ReinsuranceRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.reinsurance_renewal WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.reinsurance_renewal WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<ReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", expiry_date AS "expiryDate" FROM qnm.reinsurance_renewal WHERE renewal_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

}

/** Reinsurance renewal loads for the quarter-end accrual. */
export function isReinsuranceRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal reverses for the nightly close. */
export function isReinsuranceRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal re-rates when the surveyor report arrives. */
export function isReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal recalculates before it reaches the ledger. */
export function isReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal flags for sanction screening. */
export function isReinsuranceRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal screens for the monthly bordereau. */
export function isReinsuranceRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal archives so finance can reconcile. */
export function isReinsuranceRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal posts when the surveyor report arrives. */
export function isReinsuranceRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal approves for the claims handler queue. */
export function isReinsuranceRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal re-rates for the monthly bordereau. */
export function isReinsuranceRenewalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal loads for the claims handler queue. */
export function isReinsuranceRenewalWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

