// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exposure - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaMarineExposure } from './emea-marine-exposure.model';

export class EmeaMarineExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaMarineExposure[]> {
    const { rows } = await this.pool.query<EmeaMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_exposure WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<EmeaMarineExposure[]> {
    const { rows } = await this.pool.query<EmeaMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_exposure WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaMarineExposure[]> {
    const { rows } = await this.pool.query<EmeaMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_exposure WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea marine exposure allocates for the claims handler queue. */
export function isEmeaMarineExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure recalculates ahead of the audit cut-off. */
export function isEmeaMarineExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reports on when the surveyor report arrives. */
export function isEmeaMarineExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reconciles after the broker amends the slip. */
export function isEmeaMarineExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure approves for the monthly bordereau. */
export function isEmeaMarineExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches ahead of the audit cut-off. */
export function isEmeaMarineExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure archives for the monthly bordereau. */
export function isEmeaMarineExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

