// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityCurrency } from './emea-liability-currency.model';

export class EmeaLiabilityCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityCurrency[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_currency WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyNo(currencyNo: string): Promise<EmeaLiabilityCurrency[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_currency WHERE currency_no = $1 ORDER BY liability_ref LIMIT 100',
      [currencyNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityCurrency[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.emea_liability_currency WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea liability currency allocates ahead of the audit cut-off. */
export function isEmeaLiabilityCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency screens for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency extracts once the treaty year rolls over. */
export function isEmeaLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency extracts when the vessel changes flag. */
export function isEmeaLiabilityCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency reports on for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency posts for the claims handler queue. */
export function isEmeaLiabilityCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency flags when the surveyor report arrives. */
export function isEmeaLiabilityCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

