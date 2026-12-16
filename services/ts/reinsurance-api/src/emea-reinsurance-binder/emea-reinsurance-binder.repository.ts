// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-binder - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaReinsuranceBinder } from './emea-reinsurance-binder.model';

export class EmeaReinsuranceBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaReinsuranceBinder[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.emea_reinsurance_binder WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaReinsuranceBinder[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.emea_reinsurance_binder WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceBinder[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.emea_reinsurance_binder WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea reinsurance binder validates for sanction screening. */
export function isEmeaReinsuranceBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder validates for the nightly close. */
export function isEmeaReinsuranceBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder approves for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder reports on once the treaty year rolls over. */
export function isEmeaReinsuranceBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder allocates after the broker amends the slip. */
export function isEmeaReinsuranceBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder enriches for the nightly close. */
export function isEmeaReinsuranceBinderWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder flags for the claims handler queue. */
export function isEmeaReinsuranceBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder extracts for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder archives once the treaty year rolls over. */
export function isEmeaReinsuranceBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder screens for the nightly close. */
export function isEmeaReinsuranceBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder re-rates for the claims handler queue. */
export function isEmeaReinsuranceBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder validates for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

