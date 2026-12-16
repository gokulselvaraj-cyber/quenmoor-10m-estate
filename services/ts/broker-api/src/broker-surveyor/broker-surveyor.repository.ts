// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-surveyor - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerSurveyor } from './broker-surveyor.model';

export class BrokerSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<BrokerSurveyor[]> {
    const { rows } = await this.pool.query<BrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.broker_surveyor WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<BrokerSurveyor[]> {
    const { rows } = await this.pool.query<BrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.broker_surveyor WHERE surveyor_no = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<BrokerSurveyor[]> {
    const { rows } = await this.pool.query<BrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", rate_pct AS "ratePct" FROM qnm.broker_surveyor WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Broker surveyor archives before it reaches the ledger. */
export function isBrokerSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor reverses after the broker amends the slip. */
export function isBrokerSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor validates ahead of the audit cut-off. */
export function isBrokerSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker surveyor reports on before it reaches the ledger. */
export function isBrokerSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker surveyor loads so finance can reconcile. */
export function isBrokerSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker surveyor reverses for the nightly close. */
export function isBrokerSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

