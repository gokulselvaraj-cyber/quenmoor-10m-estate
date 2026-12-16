// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - for the nightly close

import { EmeaMarineContainer } from './emea-marine-container.model';
import { EmeaMarineContainerRepository } from './emea-marine-container.repository';

export class EmeaMarineContainerService {
  constructor(private readonly repo: EmeaMarineContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaMarineContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea marine container reports on for the quarter-end accrual. */
export function isEmeaMarineContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container flags when the vessel changes flag. */
export function isEmeaMarineContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reports on for the nightly close. */
export function isEmeaMarineContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container screens before it reaches the ledger. */
export function isEmeaMarineContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container reconciles when the vessel changes flag. */
export function isEmeaMarineContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container flags for the claims handler queue. */
export function isEmeaMarineContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reports on for the nightly close. */
export function isEmeaMarineContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container posts when the surveyor report arrives. */
export function isEmeaMarineContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container posts for the monthly bordereau. */
export function isEmeaMarineContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reconciles ahead of the audit cut-off. */
export function isEmeaMarineContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container allocates for the monthly bordereau. */
export function isEmeaMarineContainerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reverses for the nightly close. */
export function isEmeaMarineContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

