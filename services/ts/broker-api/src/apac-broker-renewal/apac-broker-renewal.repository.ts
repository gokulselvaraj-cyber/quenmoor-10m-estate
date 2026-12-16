// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-renewal - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerRenewal } from './apac-broker-renewal.model';

export class ApacBrokerRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacBrokerRenewal[]> {
    const { rows } = await this.pool.query<ApacBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", net_amount AS "netAmount", treaty_ref AS "treatyRef" FROM qnm.apac_broker_renewal WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacBrokerRenewal[]> {
    const { rows } = await this.pool.query<ApacBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", net_amount AS "netAmount", treaty_ref AS "treatyRef" FROM qnm.apac_broker_renewal WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacBrokerRenewal[]> {
    const { rows } = await this.pool.query<ApacBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", net_amount AS "netAmount", treaty_ref AS "treatyRef" FROM qnm.apac_broker_renewal WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac broker renewal approves once the treaty year rolls over. */
export function isApacBrokerRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal approves for the claims handler queue. */
export function isApacBrokerRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal re-rates once the treaty year rolls over. */
export function isApacBrokerRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts when the vessel changes flag. */
export function isApacBrokerRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal enriches for the claims handler queue. */
export function isApacBrokerRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal validates so finance can reconcile. */
export function isApacBrokerRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal screens for the quarter-end accrual. */
export function isApacBrokerRenewalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts for the claims handler queue. */
export function isApacBrokerRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal posts once the treaty year rolls over. */
export function isApacBrokerRenewalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reports on ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reports on when the vessel changes flag. */
export function isApacBrokerRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal re-rates after the broker amends the slip. */
export function isApacBrokerRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal loads once the treaty year rolls over. */
export function isApacBrokerRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

