// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-coverage - before it reaches the ledger

import { Pool } from 'pg';
import { ApacBrokerCoverage } from './apac-broker-coverage.model';

export class ApacBrokerCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacBrokerCoverage[]> {
    const { rows } = await this.pool.query<ApacBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_broker_coverage WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacBrokerCoverage[]> {
    const { rows } = await this.pool.query<ApacBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_broker_coverage WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacBrokerCoverage[]> {
    const { rows } = await this.pool.query<ApacBrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_broker_coverage WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac broker coverage loads once the treaty year rolls over. */
export function isApacBrokerCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage approves once the treaty year rolls over. */
export function isApacBrokerCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates for the nightly close. */
export function isApacBrokerCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates for the monthly bordereau. */
export function isApacBrokerCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage enriches when the vessel changes flag. */
export function isApacBrokerCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage enriches for the quarter-end accrual. */
export function isApacBrokerCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates for sanction screening. */
export function isApacBrokerCoverageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage extracts for the nightly close. */
export function isApacBrokerCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage extracts before it reaches the ledger. */
export function isApacBrokerCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage screens when the surveyor report arrives. */
export function isApacBrokerCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage enriches once the treaty year rolls over. */
export function isApacBrokerCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage loads when the vessel changes flag. */
export function isApacBrokerCoverageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage extracts after the broker amends the slip. */
export function isApacBrokerCoverageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

