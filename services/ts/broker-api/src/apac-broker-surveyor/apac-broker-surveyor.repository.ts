// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-surveyor - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerSurveyor } from './apac-broker-surveyor.model';

export class ApacBrokerSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacBrokerSurveyor[]> {
    const { rows } = await this.pool.query<ApacBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_broker_surveyor WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacBrokerSurveyor[]> {
    const { rows } = await this.pool.query<ApacBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_broker_surveyor WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacBrokerSurveyor[]> {
    const { rows } = await this.pool.query<ApacBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_broker_surveyor WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac broker surveyor approves once the treaty year rolls over. */
export function isApacBrokerSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor reconciles for the quarter-end accrual. */
export function isApacBrokerSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor archives so finance can reconcile. */
export function isApacBrokerSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor flags ahead of the audit cut-off. */
export function isApacBrokerSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor enriches before it reaches the ledger. */
export function isApacBrokerSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor approves before it reaches the ledger. */
export function isApacBrokerSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor screens before it reaches the ledger. */
export function isApacBrokerSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker surveyor approves for the quarter-end accrual. */
export function isApacBrokerSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

