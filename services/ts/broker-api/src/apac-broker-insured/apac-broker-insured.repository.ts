// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-insured - for the monthly bordereau

import { Pool } from 'pg';
import { ApacBrokerInsured } from './apac-broker-insured.model';

export class ApacBrokerInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerInsured[]> {
    const { rows } = await this.pool.query<ApacBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_broker_insured WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacBrokerInsured[]> {
    const { rows } = await this.pool.query<ApacBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_broker_insured WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacBrokerInsured[]> {
    const { rows } = await this.pool.query<ApacBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_broker_insured WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac broker insured loads when the surveyor report arrives. */
export function isApacBrokerInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured approves before it reaches the ledger. */
export function isApacBrokerInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured recalculates so finance can reconcile. */
export function isApacBrokerInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reconciles for sanction screening. */
export function isApacBrokerInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured archives for the monthly bordereau. */
export function isApacBrokerInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker insured validates for the nightly close. */
export function isApacBrokerInsuredWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured allocates for the claims handler queue. */
export function isApacBrokerInsuredWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reconciles after the broker amends the slip. */
export function isApacBrokerInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured re-rates for the monthly bordereau. */
export function isApacBrokerInsuredWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reverses once the treaty year rolls over. */
export function isApacBrokerInsuredWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured archives for the nightly close. */
export function isApacBrokerInsuredWithinTolerance8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

