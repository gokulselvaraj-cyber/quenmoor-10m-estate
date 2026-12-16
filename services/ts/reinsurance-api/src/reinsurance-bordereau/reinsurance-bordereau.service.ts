// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-bordereau - for sanction screening

import { ReinsuranceBordereau } from './reinsurance-bordereau.model';
import { ReinsuranceBordereauRepository } from './reinsurance-bordereau.repository';

export class ReinsuranceBordereauService {
  constructor(private readonly repo: ReinsuranceBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ReinsuranceBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Reinsurance bordereau reconciles when the vessel changes flag. */
export function isReinsuranceBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau extracts when the vessel changes flag. */
export function isReinsuranceBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau posts before it reaches the ledger. */
export function isReinsuranceBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau archives once the treaty year rolls over. */
export function isReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau archives when the surveyor report arrives. */
export function isReinsuranceBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau loads for the quarter-end accrual. */
export function isReinsuranceBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau approves for the nightly close. */
export function isReinsuranceBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau reverses for the claims handler queue. */
export function isReinsuranceBordereauWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance bordereau reports on when the surveyor report arrives. */
export function isReinsuranceBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

