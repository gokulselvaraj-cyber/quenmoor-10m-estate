// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-incident - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaLiabilityIncident } from './emea-liability-incident.model';

export class EmeaLiabilityIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityIncident[]> {
    const { rows } = await this.pool.query<EmeaLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", remarks AS "remarks" FROM qnm.emea_liability_incident WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaLiabilityIncident[]> {
    const { rows } = await this.pool.query<EmeaLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", remarks AS "remarks" FROM qnm.emea_liability_incident WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaLiabilityIncident[]> {
    const { rows } = await this.pool.query<EmeaLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", remarks AS "remarks" FROM qnm.emea_liability_incident WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea liability incident enriches for the nightly close. */
export function isEmeaLiabilityIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident posts when the vessel changes flag. */
export function isEmeaLiabilityIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident flags for sanction screening. */
export function isEmeaLiabilityIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident validates for the nightly close. */
export function isEmeaLiabilityIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident re-rates for the monthly bordereau. */
export function isEmeaLiabilityIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident posts so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident reverses ahead of the audit cut-off. */
export function isEmeaLiabilityIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

