// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-incident - for sanction screening

import { Pool } from 'pg';
import { EmeaBrokerIncident } from './emea-broker-incident.model';

export class EmeaBrokerIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerIncident[]> {
    const { rows } = await this.pool.query<EmeaBrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_incident WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaBrokerIncident[]> {
    const { rows } = await this.pool.query<EmeaBrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_incident WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerIncident[]> {
    const { rows } = await this.pool.query<EmeaBrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_incident WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea broker incident validates when the surveyor report arrives. */
export function isEmeaBrokerIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident flags for the claims handler queue. */
export function isEmeaBrokerIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident loads for the quarter-end accrual. */
export function isEmeaBrokerIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves for the monthly bordereau. */
export function isEmeaBrokerIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident recalculates for sanction screening. */
export function isEmeaBrokerIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident reverses for sanction screening. */
export function isEmeaBrokerIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves so finance can reconcile. */
export function isEmeaBrokerIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident reverses so finance can reconcile. */
export function isEmeaBrokerIncidentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident loads before it reaches the ledger. */
export function isEmeaBrokerIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident flags when the vessel changes flag. */
export function isEmeaBrokerIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves so finance can reconcile. */
export function isEmeaBrokerIncidentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

