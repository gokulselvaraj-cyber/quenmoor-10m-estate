// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-renewal - for the nightly close

import { Pool } from 'pg';
import { StorageRenewal } from './storage-renewal.model';

export class StorageRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<StorageRenewal[]> {
    const { rows } = await this.pool.query<StorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", container_count AS "containerCount" FROM qnm.storage_renewal WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<StorageRenewal[]> {
    const { rows } = await this.pool.query<StorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", container_count AS "containerCount" FROM qnm.storage_renewal WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<StorageRenewal[]> {
    const { rows } = await this.pool.query<StorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", container_count AS "containerCount" FROM qnm.storage_renewal WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Storage renewal re-rates for sanction screening. */
export function isStorageRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal validates for the claims handler queue. */
export function isStorageRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage renewal flags ahead of the audit cut-off. */
export function isStorageRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal approves for the claims handler queue. */
export function isStorageRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal validates for sanction screening. */
export function isStorageRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches so finance can reconcile. */
export function isStorageRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal loads for the monthly bordereau. */
export function isStorageRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches so finance can reconcile. */
export function isStorageRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches so finance can reconcile. */
export function isStorageRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage renewal approves once the treaty year rolls over. */
export function isStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal reconciles so finance can reconcile. */
export function isStorageRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts for sanction screening. */
export function isStorageRenewalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

