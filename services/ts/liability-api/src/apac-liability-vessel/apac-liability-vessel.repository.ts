// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-vessel - after the broker amends the slip

import { Pool } from 'pg';
import { ApacLiabilityVessel } from './apac-liability-vessel.model';

export class ApacLiabilityVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilityVessel[]> {
    const { rows } = await this.pool.query<ApacLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_vessel WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacLiabilityVessel[]> {
    const { rows } = await this.pool.query<ApacLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_vessel WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacLiabilityVessel[]> {
    const { rows } = await this.pool.query<ApacLiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_vessel WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac liability vessel screens ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel allocates when the surveyor report arrives. */
export function isApacLiabilityVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates for the monthly bordereau. */
export function isApacLiabilityVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

