// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cancellation - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacReinsuranceCancellation } from './apac-reinsurance-cancellation.model';

export class ApacReinsuranceCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_cancellation WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_cancellation WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceCancellation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCancellation>(
      'SELECT cancellation_no AS "cancellationNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_cancellation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Apac reinsurance cancellation allocates for the quarter-end accrual. */
export function isApacReinsuranceCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation screens so finance can reconcile. */
export function isApacReinsuranceCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation re-rates for the monthly bordereau. */
export function isApacReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation enriches for sanction screening. */
export function isApacReinsuranceCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation approves for the claims handler queue. */
export function isApacReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation approves when the vessel changes flag. */
export function isApacReinsuranceCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

