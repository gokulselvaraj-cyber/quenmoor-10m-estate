// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-renewal - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaStorageRenewal } from './emea-storage-renewal.model';

export class EmeaStorageRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStorageRenewal[]> {
    const { rows } = await this.pool.query<EmeaStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", surveyor_ref AS "surveyorRef" FROM qnm.emea_storage_renewal WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaStorageRenewal[]> {
    const { rows } = await this.pool.query<EmeaStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", surveyor_ref AS "surveyorRef" FROM qnm.emea_storage_renewal WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaStorageRenewal[]> {
    const { rows } = await this.pool.query<EmeaStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", surveyor_ref AS "surveyorRef" FROM qnm.emea_storage_renewal WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea storage renewal recalculates before it reaches the ledger. */
export function isEmeaStorageRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal archives when the vessel changes flag. */
export function isEmeaStorageRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal loads when the vessel changes flag. */
export function isEmeaStorageRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal allocates for the monthly bordereau. */
export function isEmeaStorageRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal reports on when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal screens ahead of the audit cut-off. */
export function isEmeaStorageRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal re-rates when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts for sanction screening. */
export function isEmeaStorageRenewalWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal extracts when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal enriches for the quarter-end accrual. */
export function isEmeaStorageRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

