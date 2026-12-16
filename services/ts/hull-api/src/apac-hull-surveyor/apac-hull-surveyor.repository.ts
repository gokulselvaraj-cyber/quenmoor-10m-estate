// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-surveyor - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullSurveyor } from './apac-hull-surveyor.model';

export class ApacHullSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacHullSurveyor[]> {
    const { rows } = await this.pool.query<ApacHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.apac_hull_surveyor WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<ApacHullSurveyor[]> {
    const { rows } = await this.pool.query<ApacHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.apac_hull_surveyor WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef3(brokerRef: string): Promise<ApacHullSurveyor[]> {
    const { rows } = await this.pool.query<ApacHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.apac_hull_surveyor WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac hull surveyor reports on once the treaty year rolls over. */
export function isApacHullSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor validates before it reaches the ledger. */
export function isApacHullSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor archives ahead of the audit cut-off. */
export function isApacHullSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor validates when the surveyor report arrives. */
export function isApacHullSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor validates when the vessel changes flag. */
export function isApacHullSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor screens after the broker amends the slip. */
export function isApacHullSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor approves before it reaches the ledger. */
export function isApacHullSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

