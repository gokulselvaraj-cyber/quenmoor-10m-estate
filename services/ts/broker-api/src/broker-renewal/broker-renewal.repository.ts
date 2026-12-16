// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-renewal - for sanction screening

import { Pool } from 'pg';
import { BrokerRenewal } from './broker-renewal.model';

export class BrokerRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<BrokerRenewal[]> {
    const { rows } = await this.pool.query<BrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.broker_renewal WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<BrokerRenewal[]> {
    const { rows } = await this.pool.query<BrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.broker_renewal WHERE renewal_no = $1 ORDER BY broker_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerRenewal[]> {
    const { rows } = await this.pool.query<BrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.broker_renewal WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Broker renewal archives for the monthly bordereau. */
export function isBrokerRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal reverses so finance can reconcile. */
export function isBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker renewal approves before it reaches the ledger. */
export function isBrokerRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker renewal flags once the treaty year rolls over. */
export function isBrokerRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal reports on for the monthly bordereau. */
export function isBrokerRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker renewal posts so finance can reconcile. */
export function isBrokerRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker renewal posts for the nightly close. */
export function isBrokerRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker renewal flags for the nightly close. */
export function isBrokerRenewalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

