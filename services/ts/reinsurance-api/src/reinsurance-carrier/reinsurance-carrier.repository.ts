// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-carrier - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceCarrier } from './reinsurance-carrier.model';

export class ReinsuranceCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.reinsurance_carrier WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCarrierNo(carrierNo: string): Promise<ReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.reinsurance_carrier WHERE carrier_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findByCarrierNo2(carrierNo: string): Promise<ReinsuranceCarrier[]> {
    const { rows } = await this.pool.query<ReinsuranceCarrier>(
      'SELECT carrier_no AS "carrierNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.reinsurance_carrier WHERE carrier_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [carrierNo],
    );
    return rows;
  }

}

/** Reinsurance carrier approves after the broker amends the slip. */
export function isReinsuranceCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier loads once the treaty year rolls over. */
export function isReinsuranceCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier recalculates before it reaches the ledger. */
export function isReinsuranceCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier validates once the treaty year rolls over. */
export function isReinsuranceCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier loads after the broker amends the slip. */
export function isReinsuranceCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier reconciles when the surveyor report arrives. */
export function isReinsuranceCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier extracts for the monthly bordereau. */
export function isReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier reverses after the broker amends the slip. */
export function isReinsuranceCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier screens for the claims handler queue. */
export function isReinsuranceCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier screens for the nightly close. */
export function isReinsuranceCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier enriches so finance can reconcile. */
export function isReinsuranceCarrierWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

