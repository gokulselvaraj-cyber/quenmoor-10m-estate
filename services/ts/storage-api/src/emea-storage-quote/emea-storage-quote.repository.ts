// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-quote - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageQuote } from './emea-storage-quote.model';

export class EmeaStorageQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaStorageQuote[]> {
    const { rows } = await this.pool.query<EmeaStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", line_count AS "lineCount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_quote WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaStorageQuote[]> {
    const { rows } = await this.pool.query<EmeaStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", line_count AS "lineCount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_quote WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageQuote[]> {
    const { rows } = await this.pool.query<EmeaStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", line_count AS "lineCount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_quote WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage quote recalculates for sanction screening. */
export function isEmeaStorageQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote extracts for the nightly close. */
export function isEmeaStorageQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote reports on before it reaches the ledger. */
export function isEmeaStorageQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote reports on once the treaty year rolls over. */
export function isEmeaStorageQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote approves once the treaty year rolls over. */
export function isEmeaStorageQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote approves so finance can reconcile. */
export function isEmeaStorageQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote allocates for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote extracts for sanction screening. */
export function isEmeaStorageQuoteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote extracts after the broker amends the slip. */
export function isEmeaStorageQuoteWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote screens for the monthly bordereau. */
export function isEmeaStorageQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote archives once the treaty year rolls over. */
export function isEmeaStorageQuoteWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote reverses when the vessel changes flag. */
export function isEmeaStorageQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

