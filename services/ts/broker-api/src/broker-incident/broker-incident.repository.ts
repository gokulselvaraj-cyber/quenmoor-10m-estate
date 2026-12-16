// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-incident - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerIncident } from './broker-incident.model';

export class BrokerIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<BrokerIncident[]> {
    const { rows } = await this.pool.query<BrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", created_ts AS "createdTs", expiry_date AS "expiryDate" FROM qnm.broker_incident WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<BrokerIncident[]> {
    const { rows } = await this.pool.query<BrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", created_ts AS "createdTs", expiry_date AS "expiryDate" FROM qnm.broker_incident WHERE country_code = $1 ORDER BY broker_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<BrokerIncident[]> {
    const { rows } = await this.pool.query<BrokerIncident>(
      'SELECT incident_no AS "incidentNo", broker_ref AS "brokerRef", created_ts AS "createdTs", expiry_date AS "expiryDate" FROM qnm.broker_incident WHERE incident_no = $1 ORDER BY broker_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

}

/** Broker incident validates for sanction screening. */
export function isBrokerIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident allocates before it reaches the ledger. */
export function isBrokerIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident approves for sanction screening. */
export function isBrokerIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker incident posts for the quarter-end accrual. */
export function isBrokerIncidentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident reverses for the nightly close. */
export function isBrokerIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident re-rates for the monthly bordereau. */
export function isBrokerIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident re-rates for the claims handler queue. */
export function isBrokerIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident re-rates for the monthly bordereau. */
export function isBrokerIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker incident flags once the treaty year rolls over. */
export function isBrokerIncidentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident posts after the broker amends the slip. */
export function isBrokerIncidentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker incident extracts when the surveyor report arrives. */
export function isBrokerIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

