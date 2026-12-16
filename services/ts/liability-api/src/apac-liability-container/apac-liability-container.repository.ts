// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-container - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityContainer } from './apac-liability-container.model';

export class ApacLiabilityContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerNo(containerNo: string): Promise<ApacLiabilityContainer[]> {
    const { rows } = await this.pool.query<ApacLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", quantity AS "quantity" FROM qnm.apac_liability_container WHERE container_no = $1 ORDER BY liability_ref LIMIT 500',
      [containerNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacLiabilityContainer[]> {
    const { rows } = await this.pool.query<ApacLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", quantity AS "quantity" FROM qnm.apac_liability_container WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacLiabilityContainer[]> {
    const { rows } = await this.pool.query<ApacLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", quantity AS "quantity" FROM qnm.apac_liability_container WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Apac liability container approves before it reaches the ledger. */
export function isApacLiabilityContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container enriches for the nightly close. */
export function isApacLiabilityContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container posts so finance can reconcile. */
export function isApacLiabilityContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container validates before it reaches the ledger. */
export function isApacLiabilityContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container reports on ahead of the audit cut-off. */
export function isApacLiabilityContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container reports on once the treaty year rolls over. */
export function isApacLiabilityContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container re-rates for sanction screening. */
export function isApacLiabilityContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container validates for the nightly close. */
export function isApacLiabilityContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container recalculates when the vessel changes flag. */
export function isApacLiabilityContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container reconciles for the monthly bordereau. */
export function isApacLiabilityContainerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

