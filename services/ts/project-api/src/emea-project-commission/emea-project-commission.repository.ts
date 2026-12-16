// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-commission - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaProjectCommission } from './emea-project-commission.model';

export class EmeaProjectCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaProjectCommission[]> {
    const { rows } = await this.pool.query<EmeaProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.emea_project_commission WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<EmeaProjectCommission[]> {
    const { rows } = await this.pool.query<EmeaProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.emea_project_commission WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectCommission[]> {
    const { rows } = await this.pool.query<EmeaProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.emea_project_commission WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea project commission reverses when the surveyor report arrives. */
export function isEmeaProjectCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project commission flags for the nightly close. */
export function isEmeaProjectCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission enriches once the treaty year rolls over. */
export function isEmeaProjectCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project commission archives for the claims handler queue. */
export function isEmeaProjectCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project commission reverses after the broker amends the slip. */
export function isEmeaProjectCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission enriches when the vessel changes flag. */
export function isEmeaProjectCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

