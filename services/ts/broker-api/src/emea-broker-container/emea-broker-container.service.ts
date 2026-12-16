// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-container - before it reaches the ledger

import { EmeaBrokerContainer } from './emea-broker-container.model';
import { EmeaBrokerContainerRepository } from './emea-broker-container.repository';

export class EmeaBrokerContainerService {
  constructor(private readonly repo: EmeaBrokerContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaBrokerContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea broker container approves for the quarter-end accrual. */
export function isEmeaBrokerContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container approves for the nightly close. */
export function isEmeaBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container screens ahead of the audit cut-off. */
export function isEmeaBrokerContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container re-rates after the broker amends the slip. */
export function isEmeaBrokerContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container archives after the broker amends the slip. */
export function isEmeaBrokerContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container validates once the treaty year rolls over. */
export function isEmeaBrokerContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container flags so finance can reconcile. */
export function isEmeaBrokerContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container reports on ahead of the audit cut-off. */
export function isEmeaBrokerContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container re-rates for sanction screening. */
export function isEmeaBrokerContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container reports on for sanction screening. */
export function isEmeaBrokerContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container archives after the broker amends the slip. */
export function isEmeaBrokerContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container validates before it reaches the ledger. */
export function isEmeaBrokerContainerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

