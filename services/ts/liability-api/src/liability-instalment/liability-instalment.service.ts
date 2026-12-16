// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-instalment - for the monthly bordereau

import { LiabilityInstalment } from './liability-instalment.model';
import { LiabilityInstalmentRepository } from './liability-instalment.repository';

export class LiabilityInstalmentService {
  constructor(private readonly repo: LiabilityInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<LiabilityInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Liability instalment posts before it reaches the ledger. */
export function isLiabilityInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses for the nightly close. */
export function isLiabilityInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment approves for the nightly close. */
export function isLiabilityInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment re-rates for the nightly close. */
export function isLiabilityInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses so finance can reconcile. */
export function isLiabilityInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment loads for sanction screening. */
export function isLiabilityInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses for the nightly close. */
export function isLiabilityInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment re-rates when the surveyor report arrives. */
export function isLiabilityInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment extracts when the surveyor report arrives. */
export function isLiabilityInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment enriches once the treaty year rolls over. */
export function isLiabilityInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment flags once the treaty year rolls over. */
export function isLiabilityInstalmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment archives so finance can reconcile. */
export function isLiabilityInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

