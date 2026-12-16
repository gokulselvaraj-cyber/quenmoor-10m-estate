// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-hold - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageHold } from './emea-storage-hold.model';

export class EmeaStorageHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByHoldNo(holdNo: string): Promise<EmeaStorageHold[]> {
    const { rows } = await this.pool.query<EmeaStorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_hold WHERE hold_no = $1 ORDER BY storage_ref LIMIT 500',
      [holdNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaStorageHold[]> {
    const { rows } = await this.pool.query<EmeaStorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_hold WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaStorageHold[]> {
    const { rows } = await this.pool.query<EmeaStorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_hold WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea storage hold reverses for sanction screening. */
export function isEmeaStorageHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold loads for sanction screening. */
export function isEmeaStorageHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold re-rates so finance can reconcile. */
export function isEmeaStorageHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold enriches for the nightly close. */
export function isEmeaStorageHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold approves when the surveyor report arrives. */
export function isEmeaStorageHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold re-rates when the surveyor report arrives. */
export function isEmeaStorageHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold reverses for the claims handler queue. */
export function isEmeaStorageHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold reports on for the monthly bordereau. */
export function isEmeaStorageHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold validates once the treaty year rolls over. */
export function isEmeaStorageHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold recalculates once the treaty year rolls over. */
export function isEmeaStorageHoldWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold screens for the claims handler queue. */
export function isEmeaStorageHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold validates once the treaty year rolls over. */
export function isEmeaStorageHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

