// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-voyage - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerVoyage } from './emea-broker-voyage.model';

export class EmeaBrokerVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaBrokerVoyage[]> {
    const { rows } = await this.pool.query<EmeaBrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_voyage WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerVoyage[]> {
    const { rows } = await this.pool.query<EmeaBrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_voyage WHERE country_code = $1 ORDER BY broker_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<EmeaBrokerVoyage[]> {
    const { rows } = await this.pool.query<EmeaBrokerVoyage>(
      'SELECT voyage_no AS "voyageNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_voyage WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Emea broker voyage flags for the nightly close. */
export function isEmeaBrokerVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker voyage enriches for the quarter-end accrual. */
export function isEmeaBrokerVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker voyage recalculates so finance can reconcile. */
export function isEmeaBrokerVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker voyage flags before it reaches the ledger. */
export function isEmeaBrokerVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

