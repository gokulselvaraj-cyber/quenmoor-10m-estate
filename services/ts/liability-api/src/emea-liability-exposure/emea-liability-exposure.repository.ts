// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exposure - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityExposure } from './emea-liability-exposure.model';

export class EmeaLiabilityExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaLiabilityExposure[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_exposure WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByExposureNo(exposureNo: string): Promise<EmeaLiabilityExposure[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_exposure WHERE exposure_no = $1 ORDER BY liability_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaLiabilityExposure[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_exposure WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea liability exposure validates once the treaty year rolls over. */
export function isEmeaLiabilityExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure reports on for the claims handler queue. */
export function isEmeaLiabilityExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exposure flags when the surveyor report arrives. */
export function isEmeaLiabilityExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure flags after the broker amends the slip. */
export function isEmeaLiabilityExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exposure extracts ahead of the audit cut-off. */
export function isEmeaLiabilityExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure allocates after the broker amends the slip. */
export function isEmeaLiabilityExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exposure re-rates for the quarter-end accrual. */
export function isEmeaLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure flags when the vessel changes flag. */
export function isEmeaLiabilityExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure reverses once the treaty year rolls over. */
export function isEmeaLiabilityExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

