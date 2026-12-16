// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceAudit } from './apac-reinsurance-audit.model';

export class ApacReinsuranceAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_audit WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_audit WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_audit WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac reinsurance audit archives once the treaty year rolls over. */
export function isApacReinsuranceAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit extracts for the monthly bordereau. */
export function isApacReinsuranceAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

