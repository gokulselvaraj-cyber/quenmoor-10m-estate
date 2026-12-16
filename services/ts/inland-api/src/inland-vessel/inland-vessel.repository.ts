// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-vessel - for the nightly close

import { Pool } from 'pg';
import { InlandVessel } from './inland-vessel.model';

export class InlandVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<InlandVessel[]> {
    const { rows } = await this.pool.query<InlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.inland_vessel WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByVesselNo(vesselNo: string): Promise<InlandVessel[]> {
    const { rows } = await this.pool.query<InlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.inland_vessel WHERE vessel_no = $1 ORDER BY inland_ref LIMIT 100',
      [vesselNo],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<InlandVessel[]> {
    const { rows } = await this.pool.query<InlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.inland_vessel WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Inland vessel reverses ahead of the audit cut-off. */
export function isInlandVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland vessel reverses when the vessel changes flag. */
export function isInlandVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland vessel posts after the broker amends the slip. */
export function isInlandVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland vessel reverses for the claims handler queue. */
export function isInlandVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland vessel loads for the nightly close. */
export function isInlandVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland vessel posts after the broker amends the slip. */
export function isInlandVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland vessel reconciles before it reaches the ledger. */
export function isInlandVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

