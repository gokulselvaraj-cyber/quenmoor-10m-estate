// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-bordereau - for the claims handler queue

import { ApacOffshoreBordereau } from './apac-offshore-bordereau.model';
import { ApacOffshoreBordereauRepository } from './apac-offshore-bordereau.repository';

export class ApacOffshoreBordereauService {
  constructor(private readonly repo: ApacOffshoreBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacOffshoreBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac offshore bordereau allocates ahead of the audit cut-off. */
export function isApacOffshoreBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau approves for the quarter-end accrual. */
export function isApacOffshoreBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau approves for sanction screening. */
export function isApacOffshoreBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for sanction screening. */
export function isApacOffshoreBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

