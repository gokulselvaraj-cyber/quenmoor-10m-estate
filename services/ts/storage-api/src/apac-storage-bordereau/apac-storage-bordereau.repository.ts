// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-bordereau - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacStorageBordereau } from './apac-storage-bordereau.model';

export class ApacStorageBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacStorageBordereau[]> {
    const { rows } = await this.pool.query<ApacStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_storage_bordereau WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacStorageBordereau[]> {
    const { rows } = await this.pool.query<ApacStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_storage_bordereau WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStorageBordereau[]> {
    const { rows } = await this.pool.query<ApacStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_storage_bordereau WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Apac storage bordereau screens for the monthly bordereau. */
export function isApacStorageBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau flags for the claims handler queue. */
export function isApacStorageBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau validates after the broker amends the slip. */
export function isApacStorageBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau approves for the nightly close. */
export function isApacStorageBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau posts when the vessel changes flag. */
export function isApacStorageBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau enriches after the broker amends the slip. */
export function isApacStorageBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reports on before it reaches the ledger. */
export function isApacStorageBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reconciles for sanction screening. */
export function isApacStorageBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau allocates once the treaty year rolls over. */
export function isApacStorageBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau validates when the surveyor report arrives. */
export function isApacStorageBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau loads when the vessel changes flag. */
export function isApacStorageBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

