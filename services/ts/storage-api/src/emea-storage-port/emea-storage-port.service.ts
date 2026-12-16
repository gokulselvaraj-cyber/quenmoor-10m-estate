// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-port - ahead of the audit cut-off

import { EmeaStoragePort } from './emea-storage-port.model';
import { EmeaStoragePortRepository } from './emea-storage-port.repository';

export class EmeaStoragePortService {
  constructor(private readonly repo: EmeaStoragePortRepository) {}

  async lookup(portNo: string): Promise<EmeaStoragePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea storage port re-rates after the broker amends the slip. */
export function isEmeaStoragePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port enriches for the monthly bordereau. */
export function isEmeaStoragePortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port extracts for the monthly bordereau. */
export function isEmeaStoragePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port re-rates when the surveyor report arrives. */
export function isEmeaStoragePortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port enriches for the nightly close. */
export function isEmeaStoragePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port approves when the surveyor report arrives. */
export function isEmeaStoragePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port allocates when the vessel changes flag. */
export function isEmeaStoragePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port reports on when the vessel changes flag. */
export function isEmeaStoragePortWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port recalculates for the nightly close. */
export function isEmeaStoragePortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port approves for the quarter-end accrual. */
export function isEmeaStoragePortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port screens when the vessel changes flag. */
export function isEmeaStoragePortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port reports on for sanction screening. */
export function isEmeaStoragePortWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

