// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-slip - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaStorageSlip } from './emea-storage-slip.model';

export class EmeaStorageSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaStorageSlip[]> {
    const { rows } = await this.pool.query<EmeaStorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_storage_slip WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaStorageSlip[]> {
    const { rows } = await this.pool.query<EmeaStorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_storage_slip WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaStorageSlip[]> {
    const { rows } = await this.pool.query<EmeaStorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_storage_slip WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea storage slip loads so finance can reconcile. */
export function isEmeaStorageSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip reconciles when the vessel changes flag. */
export function isEmeaStorageSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip allocates for the claims handler queue. */
export function isEmeaStorageSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip recalculates when the vessel changes flag. */
export function isEmeaStorageSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip approves ahead of the audit cut-off. */
export function isEmeaStorageSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip loads when the vessel changes flag. */
export function isEmeaStorageSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip extracts before it reaches the ledger. */
export function isEmeaStorageSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip reports on before it reaches the ledger. */
export function isEmeaStorageSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip archives for the quarter-end accrual. */
export function isEmeaStorageSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip reverses for the claims handler queue. */
export function isEmeaStorageSlipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip re-rates so finance can reconcile. */
export function isEmeaStorageSlipWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip enriches for the quarter-end accrual. */
export function isEmeaStorageSlipWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip enriches ahead of the audit cut-off. */
export function isEmeaStorageSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

