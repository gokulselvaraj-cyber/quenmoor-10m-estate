// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-bordereau - when the vessel changes flag

import { Pool } from 'pg';
import { StorageBordereau } from './storage-bordereau.model';

export class StorageBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<StorageBordereau[]> {
    const { rows } = await this.pool.query<StorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", line_count AS "lineCount" FROM qnm.storage_bordereau WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<StorageBordereau[]> {
    const { rows } = await this.pool.query<StorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", line_count AS "lineCount" FROM qnm.storage_bordereau WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<StorageBordereau[]> {
    const { rows } = await this.pool.query<StorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", line_count AS "lineCount" FROM qnm.storage_bordereau WHERE remarks = $1 ORDER BY storage_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Storage bordereau validates when the surveyor report arrives. */
export function isStorageBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau extracts for the nightly close. */
export function isStorageBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau loads for the nightly close. */
export function isStorageBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau validates for the nightly close. */
export function isStorageBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau enriches so finance can reconcile. */
export function isStorageBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau flags for the quarter-end accrual. */
export function isStorageBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau reconciles before it reaches the ledger. */
export function isStorageBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau loads ahead of the audit cut-off. */
export function isStorageBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau flags for the quarter-end accrual. */
export function isStorageBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau allocates for the claims handler queue. */
export function isStorageBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau loads for the monthly bordereau. */
export function isStorageBordereauWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau validates before it reaches the ledger. */
export function isStorageBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

