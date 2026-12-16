// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-renewal - for the claims handler queue

import { Pool } from 'pg';
import { ApacLiabilityRenewal } from './apac-liability-renewal.model';

export class ApacLiabilityRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacLiabilityRenewal[]> {
    const { rows } = await this.pool.query<ApacLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_liability_renewal WHERE priority = $1 ORDER BY liability_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<ApacLiabilityRenewal[]> {
    const { rows } = await this.pool.query<ApacLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacLiabilityRenewal[]> {
    const { rows } = await this.pool.query<ApacLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_liability_renewal WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac liability renewal extracts for the quarter-end accrual. */
export function isApacLiabilityRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal reverses for the nightly close. */
export function isApacLiabilityRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal posts so finance can reconcile. */
export function isApacLiabilityRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability renewal posts for the monthly bordereau. */
export function isApacLiabilityRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability renewal posts for the quarter-end accrual. */
export function isApacLiabilityRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

