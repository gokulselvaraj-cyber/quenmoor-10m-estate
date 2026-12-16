// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-document - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreDocument } from './offshore-document.model';

export class OffshoreDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<OffshoreDocument[]> {
    const { rows } = await this.pool.query<OffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.offshore_document WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<OffshoreDocument[]> {
    const { rows } = await this.pool.query<OffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.offshore_document WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<OffshoreDocument[]> {
    const { rows } = await this.pool.query<OffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.offshore_document WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Offshore document enriches after the broker amends the slip. */
export function isOffshoreDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document enriches for the claims handler queue. */
export function isOffshoreDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document reports on ahead of the audit cut-off. */
export function isOffshoreDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document approves for sanction screening. */
export function isOffshoreDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document reverses once the treaty year rolls over. */
export function isOffshoreDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document reverses when the surveyor report arrives. */
export function isOffshoreDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document validates for the claims handler queue. */
export function isOffshoreDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document approves when the vessel changes flag. */
export function isOffshoreDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document reconciles ahead of the audit cut-off. */
export function isOffshoreDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore document reports on after the broker amends the slip. */
export function isOffshoreDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document recalculates for the quarter-end accrual. */
export function isOffshoreDocumentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore document re-rates when the vessel changes flag. */
export function isOffshoreDocumentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore document allocates for the nightly close. */
export function isOffshoreDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

