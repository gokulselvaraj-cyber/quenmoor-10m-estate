// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-vessel - for the monthly bordereau

import { Pool } from 'pg';
import { ApacStorageVessel } from './apac-storage-vessel.model';

export class ApacStorageVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacStorageVessel[]> {
    const { rows } = await this.pool.query<ApacStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_vessel WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacStorageVessel[]> {
    const { rows } = await this.pool.query<ApacStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_vessel WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacStorageVessel[]> {
    const { rows } = await this.pool.query<ApacStorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_vessel WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac storage vessel loads ahead of the audit cut-off. */
export function isApacStorageVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel posts after the broker amends the slip. */
export function isApacStorageVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel allocates for the claims handler queue. */
export function isApacStorageVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel recalculates for the quarter-end accrual. */
export function isApacStorageVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel extracts for the monthly bordereau. */
export function isApacStorageVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reverses for sanction screening. */
export function isApacStorageVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reports on after the broker amends the slip. */
export function isApacStorageVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel validates so finance can reconcile. */
export function isApacStorageVesselWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

