// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-incident - for sanction screening

import { Pool } from 'pg';
import { StorageIncident } from './storage-incident.model';

export class StorageIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageIncident[]> {
    const { rows } = await this.pool.query<StorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.storage_incident WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<StorageIncident[]> {
    const { rows } = await this.pool.query<StorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.storage_incident WHERE incident_no = $1 ORDER BY storage_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<StorageIncident[]> {
    const { rows } = await this.pool.query<StorageIncident>(
      'SELECT incident_no AS "incidentNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.storage_incident WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Storage incident re-rates when the vessel changes flag. */
export function isStorageIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage incident archives for the nightly close. */
export function isStorageIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident validates for the monthly bordereau. */
export function isStorageIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage incident extracts after the broker amends the slip. */
export function isStorageIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage incident loads when the vessel changes flag. */
export function isStorageIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage incident reconciles once the treaty year rolls over. */
export function isStorageIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage incident posts ahead of the audit cut-off. */
export function isStorageIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

