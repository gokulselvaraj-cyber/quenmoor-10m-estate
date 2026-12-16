// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-depot - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaLiabilityDepot } from './emea-liability-depot.model';

export class EmeaLiabilityDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaLiabilityDepot[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_liability_depot WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaLiabilityDepot[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_liability_depot WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityDepot[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDepot>(
      'SELECT depot_no AS "depotNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_liability_depot WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea liability depot reconciles for the monthly bordereau. */
export function isEmeaLiabilityDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot reports on before it reaches the ledger. */
export function isEmeaLiabilityDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot flags for the claims handler queue. */
export function isEmeaLiabilityDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot enriches for the nightly close. */
export function isEmeaLiabilityDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts for sanction screening. */
export function isEmeaLiabilityDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot enriches for the monthly bordereau. */
export function isEmeaLiabilityDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot reports on ahead of the audit cut-off. */
export function isEmeaLiabilityDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot archives for sanction screening. */
export function isEmeaLiabilityDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot re-rates for the quarter-end accrual. */
export function isEmeaLiabilityDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot reports on for the monthly bordereau. */
export function isEmeaLiabilityDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot reports on so finance can reconcile. */
export function isEmeaLiabilityDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot posts for sanction screening. */
export function isEmeaLiabilityDepotWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

