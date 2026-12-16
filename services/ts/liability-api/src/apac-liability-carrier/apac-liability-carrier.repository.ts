// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - for the nightly close

import { Pool } from 'pg';
import { ApacLiabilityCarrier } from './apac-liability-carrier.model';

export class ApacLiabilityCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityCarrier[]> {
    const { rows } = await this.pool.query<ApacLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.apac_liability_carrier WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacLiabilityCarrier[]> {
    const { rows } = await this.pool.query<ApacLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.apac_liability_carrier WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacLiabilityCarrier[]> {
    const { rows } = await this.pool.query<ApacLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.apac_liability_carrier WHERE peril_code = $1 ORDER BY liability_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac liability carrier reconciles for the nightly close. */
export function isApacLiabilityCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier reverses when the vessel changes flag. */
export function isApacLiabilityCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier loads so finance can reconcile. */
export function isApacLiabilityCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

