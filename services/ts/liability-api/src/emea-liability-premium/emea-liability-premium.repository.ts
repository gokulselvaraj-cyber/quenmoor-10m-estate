// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-premium - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityPremium } from './emea-liability-premium.model';

export class EmeaLiabilityPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaLiabilityPremium[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_liability_premium WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityPremium[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_liability_premium WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityPremium[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPremium>(
      'SELECT premium_no AS "premiumNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.emea_liability_premium WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea liability premium posts so finance can reconcile. */
export function isEmeaLiabilityPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium reports on once the treaty year rolls over. */
export function isEmeaLiabilityPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium approves so finance can reconcile. */
export function isEmeaLiabilityPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium validates for the quarter-end accrual. */
export function isEmeaLiabilityPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium loads when the vessel changes flag. */
export function isEmeaLiabilityPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium re-rates once the treaty year rolls over. */
export function isEmeaLiabilityPremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium reconciles once the treaty year rolls over. */
export function isEmeaLiabilityPremiumWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium flags for sanction screening. */
export function isEmeaLiabilityPremiumWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium allocates for sanction screening. */
export function isEmeaLiabilityPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium screens after the broker amends the slip. */
export function isEmeaLiabilityPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium loads when the vessel changes flag. */
export function isEmeaLiabilityPremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

