// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-incident - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandIncident } from './apac-inland-incident.model';

export class ApacInlandIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByIncidentNo(incidentNo: string): Promise<ApacInlandIncident[]> {
    const { rows } = await this.pool.query<ApacInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.apac_inland_incident WHERE incident_no = $1 ORDER BY inland_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacInlandIncident[]> {
    const { rows } = await this.pool.query<ApacInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.apac_inland_incident WHERE container_count = $1 ORDER BY inland_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacInlandIncident[]> {
    const { rows } = await this.pool.query<ApacInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.apac_inland_incident WHERE line_count = $1 ORDER BY inland_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac inland incident re-rates when the surveyor report arrives. */
export function isApacInlandIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident reconciles when the vessel changes flag. */
export function isApacInlandIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident enriches for sanction screening. */
export function isApacInlandIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident posts ahead of the audit cut-off. */
export function isApacInlandIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates ahead of the audit cut-off. */
export function isApacInlandIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident reverses after the broker amends the slip. */
export function isApacInlandIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident extracts when the surveyor report arrives. */
export function isApacInlandIncidentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident posts after the broker amends the slip. */
export function isApacInlandIncidentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident archives after the broker amends the slip. */
export function isApacInlandIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident screens when the vessel changes flag. */
export function isApacInlandIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

