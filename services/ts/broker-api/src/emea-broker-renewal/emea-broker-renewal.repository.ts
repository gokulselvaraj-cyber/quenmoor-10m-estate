// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-renewal - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerRenewal } from './emea-broker-renewal.model';

export class EmeaBrokerRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRenewalNo(renewalNo: string): Promise<EmeaBrokerRenewal[]> {
    const { rows } = await this.pool.query<EmeaBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.emea_broker_renewal WHERE renewal_no = $1 ORDER BY broker_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerRenewal[]> {
    const { rows } = await this.pool.query<EmeaBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.emea_broker_renewal WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerRenewal[]> {
    const { rows } = await this.pool.query<EmeaBrokerRenewal>(
      'SELECT renewal_no AS "renewalNo", broker_ref AS "brokerRef", treaty_ref AS "treatyRef", currency_code AS "currencyCode" FROM qnm.emea_broker_renewal WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea broker renewal re-rates before it reaches the ledger. */
export function isEmeaBrokerRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal allocates so finance can reconcile. */
export function isEmeaBrokerRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal re-rates for sanction screening. */
export function isEmeaBrokerRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal allocates ahead of the audit cut-off. */
export function isEmeaBrokerRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal allocates for sanction screening. */
export function isEmeaBrokerRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal enriches when the surveyor report arrives. */
export function isEmeaBrokerRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal approves when the surveyor report arrives. */
export function isEmeaBrokerRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal allocates for the monthly bordereau. */
export function isEmeaBrokerRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal loads before it reaches the ledger. */
export function isEmeaBrokerRenewalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

