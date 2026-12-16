// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exposure - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsuranceExposure } from './emea-reinsurance-exposure.model';

export class EmeaReinsuranceExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceExposure[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.emea_reinsurance_exposure WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaReinsuranceExposure[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.emea_reinsurance_exposure WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaReinsuranceExposure[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.emea_reinsurance_exposure WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea reinsurance exposure recalculates after the broker amends the slip. */
export function isEmeaReinsuranceExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags when the vessel changes flag. */
export function isEmeaReinsuranceExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure allocates when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure reconciles for the quarter-end accrual. */
export function isEmeaReinsuranceExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure allocates before it reaches the ledger. */
export function isEmeaReinsuranceExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure archives when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure allocates before it reaches the ledger. */
export function isEmeaReinsuranceExposureWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure archives for sanction screening. */
export function isEmeaReinsuranceExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

