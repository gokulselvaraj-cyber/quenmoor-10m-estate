// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-recovery - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerRecovery } from './emea-broker-recovery.model';

export class EmeaBrokerRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerRecovery[]> {
    const { rows } = await this.pool.query<EmeaBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_broker_recovery WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<EmeaBrokerRecovery[]> {
    const { rows } = await this.pool.query<EmeaBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_broker_recovery WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerRecovery[]> {
    const { rows } = await this.pool.query<EmeaBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.emea_broker_recovery WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea broker recovery extracts before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reports on so finance can reconcile. */
export function isEmeaBrokerRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates ahead of the audit cut-off. */
export function isEmeaBrokerRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reconciles when the surveyor report arrives. */
export function isEmeaBrokerRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery recalculates for sanction screening. */
export function isEmeaBrokerRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery allocates when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery archives before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery archives for the claims handler queue. */
export function isEmeaBrokerRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery allocates before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reconciles once the treaty year rolls over. */
export function isEmeaBrokerRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery loads before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

