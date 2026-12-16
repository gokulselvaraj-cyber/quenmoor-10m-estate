// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-incident - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityIncident } from './liability-incident.model';

export class LiabilityIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityIncident[]> {
    const { rows } = await this.pool.query<LiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.liability_incident WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<LiabilityIncident[]> {
    const { rows } = await this.pool.query<LiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.liability_incident WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<LiabilityIncident[]> {
    const { rows } = await this.pool.query<LiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.liability_incident WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Liability incident approves after the broker amends the slip. */
export function isLiabilityIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident enriches when the surveyor report arrives. */
export function isLiabilityIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident approves before it reaches the ledger. */
export function isLiabilityIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident posts once the treaty year rolls over. */
export function isLiabilityIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident posts when the surveyor report arrives. */
export function isLiabilityIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident screens for the claims handler queue. */
export function isLiabilityIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident reconciles when the vessel changes flag. */
export function isLiabilityIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident approves when the vessel changes flag. */
export function isLiabilityIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident reports on for the nightly close. */
export function isLiabilityIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident reverses once the treaty year rolls over. */
export function isLiabilityIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident posts once the treaty year rolls over. */
export function isLiabilityIncidentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident reverses once the treaty year rolls over. */
export function isLiabilityIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

