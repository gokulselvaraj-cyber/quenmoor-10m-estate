// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-bordereau - ahead of the audit cut-off

import { ApacLiabilityBordereau } from './apac-liability-bordereau.model';
import { ApacLiabilityBordereauRepository } from './apac-liability-bordereau.repository';

export class ApacLiabilityBordereauService {
  constructor(private readonly repo: ApacLiabilityBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacLiabilityBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac liability bordereau posts for the quarter-end accrual. */
export function isApacLiabilityBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau flags before it reaches the ledger. */
export function isApacLiabilityBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau recalculates for the quarter-end accrual. */
export function isApacLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau screens when the surveyor report arrives. */
export function isApacLiabilityBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau posts for the quarter-end accrual. */
export function isApacLiabilityBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau recalculates before it reaches the ledger. */
export function isApacLiabilityBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

