// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaBrokerCoverage } from './emea-broker-coverage.model';

export class EmeaBrokerCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaBrokerCoverage[]> {
    const { rows } = await this.pool.query<EmeaBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.emea_broker_coverage WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaBrokerCoverage[]> {
    const { rows } = await this.pool.query<EmeaBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.emea_broker_coverage WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaBrokerCoverage[]> {
    const { rows } = await this.pool.query<EmeaBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.emea_broker_coverage WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea broker coverage loads for sanction screening. */
export function isEmeaBrokerCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage archives after the broker amends the slip. */
export function isEmeaBrokerCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage loads when the vessel changes flag. */
export function isEmeaBrokerCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage validates when the vessel changes flag. */
export function isEmeaBrokerCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage validates when the surveyor report arrives. */
export function isEmeaBrokerCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage screens after the broker amends the slip. */
export function isEmeaBrokerCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage flags for the nightly close. */
export function isEmeaBrokerCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

