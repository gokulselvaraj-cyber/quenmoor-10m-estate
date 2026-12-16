// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-port - for the nightly close

import { ApacCargoPort } from './apac-cargo-port.model';
import { ApacCargoPortRepository } from './apac-cargo-port.repository';

export class ApacCargoPortService {
  constructor(private readonly repo: ApacCargoPortRepository) {}

  async lookup(portNo: string): Promise<ApacCargoPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac cargo port approves for the quarter-end accrual. */
export function isApacCargoPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo port allocates for the monthly bordereau. */
export function isApacCargoPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port screens for the monthly bordereau. */
export function isApacCargoPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port re-rates when the surveyor report arrives. */
export function isApacCargoPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

