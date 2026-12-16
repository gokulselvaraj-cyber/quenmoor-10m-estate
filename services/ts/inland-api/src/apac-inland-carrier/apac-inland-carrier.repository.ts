// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-carrier - for the monthly bordereau

import { Pool } from 'pg';
import { ApacInlandCarrier } from './apac-inland-carrier.model';

export class ApacInlandCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacInlandCarrier[]> {
    const { rows } = await this.pool.query<ApacInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_inland_carrier WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacInlandCarrier[]> {
    const { rows } = await this.pool.query<ApacInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_inland_carrier WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacInlandCarrier[]> {
    const { rows } = await this.pool.query<ApacInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_inland_carrier WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac inland carrier re-rates so finance can reconcile. */
export function isApacInlandCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier re-rates after the broker amends the slip. */
export function isApacInlandCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier re-rates for sanction screening. */
export function isApacInlandCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier loads for the monthly bordereau. */
export function isApacInlandCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier flags for the monthly bordereau. */
export function isApacInlandCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier re-rates when the surveyor report arrives. */
export function isApacInlandCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier loads once the treaty year rolls over. */
export function isApacInlandCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier approves when the vessel changes flag. */
export function isApacInlandCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

