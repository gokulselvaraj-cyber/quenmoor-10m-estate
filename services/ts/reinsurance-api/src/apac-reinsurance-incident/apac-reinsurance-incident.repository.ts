// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-incident - for the monthly bordereau

import { Pool } from 'pg';
import { ApacReinsuranceIncident } from './apac-reinsurance-incident.model';

export class ApacReinsuranceIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ApacReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.apac_reinsurance_incident WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ApacReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.apac_reinsurance_incident WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<ApacReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ApacReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.apac_reinsurance_incident WHERE incident_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

}

/** Apac reinsurance incident loads when the surveyor report arrives. */
export function isApacReinsuranceIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident enriches ahead of the audit cut-off. */
export function isApacReinsuranceIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident approves for the nightly close. */
export function isApacReinsuranceIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident allocates so finance can reconcile. */
export function isApacReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

