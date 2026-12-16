// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-accumulation - for the nightly close

import { ApacLiabilityAccumulation } from './apac-liability-accumulation.model';
import { ApacLiabilityAccumulationRepository } from './apac-liability-accumulation.repository';

export class ApacLiabilityAccumulationService {
  constructor(private readonly repo: ApacLiabilityAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacLiabilityAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac liability accumulation re-rates when the vessel changes flag. */
export function isApacLiabilityAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reconciles after the broker amends the slip. */
export function isApacLiabilityAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation loads before it reaches the ledger. */
export function isApacLiabilityAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reports on for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reports on when the surveyor report arrives. */
export function isApacLiabilityAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation loads for the claims handler queue. */
export function isApacLiabilityAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation recalculates for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation archives before it reaches the ledger. */
export function isApacLiabilityAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation extracts for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation flags once the treaty year rolls over. */
export function isApacLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation allocates when the surveyor report arrives. */
export function isApacLiabilityAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reports on for sanction screening. */
export function isApacLiabilityAccumulationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

