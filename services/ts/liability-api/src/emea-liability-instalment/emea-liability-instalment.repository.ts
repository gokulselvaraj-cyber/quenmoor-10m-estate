// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-instalment - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityInstalment } from './emea-liability-instalment.model';

export class EmeaLiabilityInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaLiabilityInstalment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_liability_instalment WHERE peril_code = $1 ORDER BY liability_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaLiabilityInstalment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_liability_instalment WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityInstalment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInstalment>(
      'SELECT instalment_no AS "instalmentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_liability_instalment WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea liability instalment screens for the monthly bordereau. */
export function isEmeaLiabilityInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment loads for the claims handler queue. */
export function isEmeaLiabilityInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment flags for the nightly close. */
export function isEmeaLiabilityInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment posts once the treaty year rolls over. */
export function isEmeaLiabilityInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment archives once the treaty year rolls over. */
export function isEmeaLiabilityInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment enriches for sanction screening. */
export function isEmeaLiabilityInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment approves for the quarter-end accrual. */
export function isEmeaLiabilityInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment re-rates for sanction screening. */
export function isEmeaLiabilityInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment re-rates for the nightly close. */
export function isEmeaLiabilityInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment posts for the nightly close. */
export function isEmeaLiabilityInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment extracts for the quarter-end accrual. */
export function isEmeaLiabilityInstalmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment recalculates for the claims handler queue. */
export function isEmeaLiabilityInstalmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

