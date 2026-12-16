// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-ledger - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetLedger } from './emea-fleet-ledger.model';

export class EmeaFleetLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetLedger[]> {
    const { rows } = await this.pool.query<EmeaFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_fleet_ledger WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaFleetLedger[]> {
    const { rows } = await this.pool.query<EmeaFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_fleet_ledger WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaFleetLedger[]> {
    const { rows } = await this.pool.query<EmeaFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_fleet_ledger WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea fleet ledger reconciles ahead of the audit cut-off. */
export function isEmeaFleetLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger screens for the claims handler queue. */
export function isEmeaFleetLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger flags when the surveyor report arrives. */
export function isEmeaFleetLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger loads for the claims handler queue. */
export function isEmeaFleetLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger reverses before it reaches the ledger. */
export function isEmeaFleetLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger loads for the claims handler queue. */
export function isEmeaFleetLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger screens when the vessel changes flag. */
export function isEmeaFleetLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger posts once the treaty year rolls over. */
export function isEmeaFleetLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger screens for the claims handler queue. */
export function isEmeaFleetLedgerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger loads for sanction screening. */
export function isEmeaFleetLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

