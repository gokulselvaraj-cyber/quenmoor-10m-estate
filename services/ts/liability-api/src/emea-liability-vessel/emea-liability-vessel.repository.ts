// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-vessel - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityVessel } from './emea-liability-vessel.model';

export class EmeaLiabilityVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityVessel[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_liability_vessel WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityVessel[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_liability_vessel WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilityVessel[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_liability_vessel WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea liability vessel posts ahead of the audit cut-off. */
export function isEmeaLiabilityVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel enriches for the monthly bordereau. */
export function isEmeaLiabilityVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

