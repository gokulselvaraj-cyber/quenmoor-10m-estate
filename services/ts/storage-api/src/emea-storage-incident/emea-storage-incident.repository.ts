// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-incident - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageIncident } from './emea-storage-incident.model';

export class EmeaStorageIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaStorageIncident[]> {
    const { rows } = await this.pool.query<EmeaStorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_storage_incident WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageIncident[]> {
    const { rows } = await this.pool.query<EmeaStorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_storage_incident WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaStorageIncident[]> {
    const { rows } = await this.pool.query<EmeaStorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_storage_incident WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea storage incident reconciles ahead of the audit cut-off. */
export function isEmeaStorageIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident recalculates after the broker amends the slip. */
export function isEmeaStorageIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident approves when the surveyor report arrives. */
export function isEmeaStorageIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident reports on when the surveyor report arrives. */
export function isEmeaStorageIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident flags so finance can reconcile. */
export function isEmeaStorageIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident enriches so finance can reconcile. */
export function isEmeaStorageIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident re-rates for the monthly bordereau. */
export function isEmeaStorageIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident reverses for the monthly bordereau. */
export function isEmeaStorageIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident recalculates once the treaty year rolls over. */
export function isEmeaStorageIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident archives after the broker amends the slip. */
export function isEmeaStorageIncidentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

