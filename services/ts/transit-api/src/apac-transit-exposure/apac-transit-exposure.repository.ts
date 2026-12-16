// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exposure - for sanction screening

import { Pool } from 'pg';
import { ApacTransitExposure } from './apac-transit-exposure.model';

export class ApacTransitExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacTransitExposure[]> {
    const { rows } = await this.pool.query<ApacTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_exposure WHERE line_count = $1 ORDER BY transit_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacTransitExposure[]> {
    const { rows } = await this.pool.query<ApacTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_exposure WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByExposureNo(exposureNo: string): Promise<ApacTransitExposure[]> {
    const { rows } = await this.pool.query<ApacTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_exposure WHERE exposure_no = $1 ORDER BY transit_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

}

/** Apac transit exposure posts so finance can reconcile. */
export function isApacTransitExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure validates for the nightly close. */
export function isApacTransitExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exposure enriches ahead of the audit cut-off. */
export function isApacTransitExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exposure approves for sanction screening. */
export function isApacTransitExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exposure flags for sanction screening. */
export function isApacTransitExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exposure flags for the claims handler queue. */
export function isApacTransitExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure screens before it reaches the ledger. */
export function isApacTransitExposureWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

