// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-surveyor - so finance can reconcile

import { Pool } from 'pg';
import { InlandSurveyor } from './inland-surveyor.model';

export class InlandSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<InlandSurveyor[]> {
    const { rows } = await this.pool.query<InlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.inland_surveyor WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<InlandSurveyor[]> {
    const { rows } = await this.pool.query<InlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.inland_surveyor WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<InlandSurveyor[]> {
    const { rows } = await this.pool.query<InlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", quantity AS "quantity" FROM qnm.inland_surveyor WHERE surveyor_no = $1 ORDER BY inland_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

}

/** Inland surveyor posts for the monthly bordereau. */
export function isInlandSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor loads ahead of the audit cut-off. */
export function isInlandSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor validates for the claims handler queue. */
export function isInlandSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor reverses when the vessel changes flag. */
export function isInlandSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland surveyor posts for the nightly close. */
export function isInlandSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor reconciles so finance can reconcile. */
export function isInlandSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor posts for the nightly close. */
export function isInlandSurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor reconciles for the claims handler queue. */
export function isInlandSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland surveyor archives when the surveyor report arrives. */
export function isInlandSurveyorWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland surveyor reports on ahead of the audit cut-off. */
export function isInlandSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

