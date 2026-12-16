// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-tariff - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaLiabilityTariff } from './emea-liability-tariff.model';

export class EmeaLiabilityTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaLiabilityTariff[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.emea_liability_tariff WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<EmeaLiabilityTariff[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.emea_liability_tariff WHERE tariff_no = $1 ORDER BY liability_ref LIMIT 100',
      [tariffNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaLiabilityTariff[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTariff>(
      'SELECT tariff_no AS "tariffNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.emea_liability_tariff WHERE effective_date = $1 ORDER BY liability_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea liability tariff approves once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff flags when the surveyor report arrives. */
export function isEmeaLiabilityTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff posts for the claims handler queue. */
export function isEmeaLiabilityTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff approves before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff posts for the quarter-end accrual. */
export function isEmeaLiabilityTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff posts for the quarter-end accrual. */
export function isEmeaLiabilityTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff reports on before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff reports on when the vessel changes flag. */
export function isEmeaLiabilityTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff extracts once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff approves for the nightly close. */
export function isEmeaLiabilityTariffWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches when the surveyor report arrives. */
export function isEmeaLiabilityTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff reconciles for sanction screening. */
export function isEmeaLiabilityTariffWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff extracts before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

