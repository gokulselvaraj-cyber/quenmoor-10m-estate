// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-surveyor - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandSurveyor } from './apac-inland-surveyor.model';

export class ApacInlandSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacInlandSurveyor[]> {
    const { rows } = await this.pool.query<ApacInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.apac_inland_surveyor WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacInlandSurveyor[]> {
    const { rows } = await this.pool.query<ApacInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.apac_inland_surveyor WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandSurveyor[]> {
    const { rows } = await this.pool.query<ApacInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.apac_inland_surveyor WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac inland surveyor recalculates once the treaty year rolls over. */
export function isApacInlandSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor validates after the broker amends the slip. */
export function isApacInlandSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor reconciles for the claims handler queue. */
export function isApacInlandSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

