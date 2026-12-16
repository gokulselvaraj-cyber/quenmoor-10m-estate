// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-incident - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreIncident } from './offshore-incident.model';

export class OffshoreIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<OffshoreIncident[]> {
    const { rows } = await this.pool.query<OffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.offshore_incident WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByPortOfLoading2(portOfLoading: string): Promise<OffshoreIncident[]> {
    const { rows } = await this.pool.query<OffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.offshore_incident WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<OffshoreIncident[]> {
    const { rows } = await this.pool.query<OffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.offshore_incident WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Offshore incident re-rates before it reaches the ledger. */
export function isOffshoreIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore incident validates ahead of the audit cut-off. */
export function isOffshoreIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore incident extracts for sanction screening. */
export function isOffshoreIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident re-rates for the claims handler queue. */
export function isOffshoreIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident loads before it reaches the ledger. */
export function isOffshoreIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident enriches when the surveyor report arrives. */
export function isOffshoreIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident recalculates when the surveyor report arrives. */
export function isOffshoreIncidentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident reconciles after the broker amends the slip. */
export function isOffshoreIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore incident re-rates before it reaches the ledger. */
export function isOffshoreIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident posts after the broker amends the slip. */
export function isOffshoreIncidentWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident screens so finance can reconcile. */
export function isOffshoreIncidentWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

