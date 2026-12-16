// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-renewal - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceRenewal } from './apac-reinsurance-renewal.model';

export class ApacReinsuranceRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.apac_reinsurance_renewal WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.apac_reinsurance_renewal WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.apac_reinsurance_renewal WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac reinsurance renewal reconciles so finance can reconcile. */
export function isApacReinsuranceRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal validates so finance can reconcile. */
export function isApacReinsuranceRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal posts before it reaches the ledger. */
export function isApacReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal screens for sanction screening. */
export function isApacReinsuranceRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

