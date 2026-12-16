// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reconciliation - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetReconciliation } from './emea-fleet-reconciliation.model';

export class EmeaFleetReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaFleetReconciliation[]> {
    const { rows } = await this.pool.query<EmeaFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_reconciliation WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<EmeaFleetReconciliation[]> {
    const { rows } = await this.pool.query<EmeaFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_reconciliation WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaFleetReconciliation[]> {
    const { rows } = await this.pool.query<EmeaFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_reconciliation WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea fleet reconciliation extracts for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation enriches when the vessel changes flag. */
export function isEmeaFleetReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation archives once the treaty year rolls over. */
export function isEmeaFleetReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation recalculates ahead of the audit cut-off. */
export function isEmeaFleetReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation validates when the surveyor report arrives. */
export function isEmeaFleetReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation archives ahead of the audit cut-off. */
export function isEmeaFleetReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation reconciles after the broker amends the slip. */
export function isEmeaFleetReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation loads before it reaches the ledger. */
export function isEmeaFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation posts after the broker amends the slip. */
export function isEmeaFleetReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation recalculates for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

