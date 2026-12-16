// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exposure - for sanction screening

import { Pool } from 'pg';
import { MarineExposure } from './marine-exposure.model';

export class MarineExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<MarineExposure[]> {
    const { rows } = await this.pool.query<MarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.marine_exposure WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<MarineExposure[]> {
    const { rows } = await this.pool.query<MarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.marine_exposure WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<MarineExposure[]> {
    const { rows } = await this.pool.query<MarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", treaty_ref AS "treatyRef" FROM qnm.marine_exposure WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Marine exposure allocates once the treaty year rolls over. */
export function isMarineExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure reverses for the nightly close. */
export function isMarineExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure re-rates for the nightly close. */
export function isMarineExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exposure validates before it reaches the ledger. */
export function isMarineExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure posts for sanction screening. */
export function isMarineExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure reports on after the broker amends the slip. */
export function isMarineExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

