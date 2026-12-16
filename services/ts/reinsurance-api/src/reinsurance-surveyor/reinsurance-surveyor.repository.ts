// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-surveyor - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsuranceSurveyor } from './reinsurance-surveyor.model';

export class ReinsuranceSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.reinsurance_surveyor WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<ReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.reinsurance_surveyor WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.reinsurance_surveyor WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Reinsurance surveyor reports on for the quarter-end accrual. */
export function isReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reconciles once the treaty year rolls over. */
export function isReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor enriches after the broker amends the slip. */
export function isReinsuranceSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor flags when the vessel changes flag. */
export function isReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor flags for the quarter-end accrual. */
export function isReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reverses after the broker amends the slip. */
export function isReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor loads for the nightly close. */
export function isReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reverses when the vessel changes flag. */
export function isReinsuranceSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

