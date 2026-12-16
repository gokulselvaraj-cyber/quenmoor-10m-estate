// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-bordereau - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaReinsuranceBordereau } from './emea-reinsurance-bordereau.model';

export class EmeaReinsuranceBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_bordereau WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_bordereau WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_bordereau WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea reinsurance bordereau flags before it reaches the ledger. */
export function isEmeaReinsuranceBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau extracts after the broker amends the slip. */
export function isEmeaReinsuranceBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reports on when the surveyor report arrives. */
export function isEmeaReinsuranceBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau screens so finance can reconcile. */
export function isEmeaReinsuranceBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reverses for the nightly close. */
export function isEmeaReinsuranceBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reconciles for the nightly close. */
export function isEmeaReinsuranceBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau enriches for the claims handler queue. */
export function isEmeaReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau recalculates when the vessel changes flag. */
export function isEmeaReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

