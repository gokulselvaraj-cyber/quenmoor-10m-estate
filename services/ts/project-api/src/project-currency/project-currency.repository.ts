// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-currency - for the quarter-end accrual

import { Pool } from 'pg';
import { ProjectCurrency } from './project-currency.model';

export class ProjectCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ProjectCurrency[]> {
    const { rows } = await this.pool.query<ProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", cargo_class AS "cargoClass", port_of_discharge AS "portOfDischarge" FROM qnm.project_currency WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ProjectCurrency[]> {
    const { rows } = await this.pool.query<ProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", cargo_class AS "cargoClass", port_of_discharge AS "portOfDischarge" FROM qnm.project_currency WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ProjectCurrency[]> {
    const { rows } = await this.pool.query<ProjectCurrency>(
      'SELECT currency_no AS "currencyNo", project_ref AS "projectRef", cargo_class AS "cargoClass", port_of_discharge AS "portOfDischarge" FROM qnm.project_currency WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Project currency loads before it reaches the ledger. */
export function isProjectCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency approves for the quarter-end accrual. */
export function isProjectCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency archives for the nightly close. */
export function isProjectCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency reports on before it reaches the ledger. */
export function isProjectCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency screens when the surveyor report arrives. */
export function isProjectCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency recalculates ahead of the audit cut-off. */
export function isProjectCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency allocates ahead of the audit cut-off. */
export function isProjectCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency validates for the quarter-end accrual. */
export function isProjectCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency archives for the monthly bordereau. */
export function isProjectCurrencyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency recalculates ahead of the audit cut-off. */
export function isProjectCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency loads for the nightly close. */
export function isProjectCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project currency reconciles for sanction screening. */
export function isProjectCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project currency extracts for sanction screening. */
export function isProjectCurrencyWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

