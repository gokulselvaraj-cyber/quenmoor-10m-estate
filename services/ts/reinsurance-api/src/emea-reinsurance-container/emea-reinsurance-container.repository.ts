// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-container - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceContainer } from './emea-reinsurance-container.model';

export class EmeaReinsuranceContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaReinsuranceContainer[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_container WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaReinsuranceContainer[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_container WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaReinsuranceContainer[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_container WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea reinsurance container loads when the surveyor report arrives. */
export function isEmeaReinsuranceContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container reports on for the monthly bordereau. */
export function isEmeaReinsuranceContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container reverses when the surveyor report arrives. */
export function isEmeaReinsuranceContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container loads for the quarter-end accrual. */
export function isEmeaReinsuranceContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container screens before it reaches the ledger. */
export function isEmeaReinsuranceContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container extracts so finance can reconcile. */
export function isEmeaReinsuranceContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container posts for the claims handler queue. */
export function isEmeaReinsuranceContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

