// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-container - ahead of the audit cut-off

import { EmeaInlandContainer } from './emea-inland-container.model';
import { EmeaInlandContainerRepository } from './emea-inland-container.repository';

export class EmeaInlandContainerService {
  constructor(private readonly repo: EmeaInlandContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaInlandContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea inland container flags so finance can reconcile. */
export function isEmeaInlandContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container reports on for the claims handler queue. */
export function isEmeaInlandContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container flags ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container validates when the surveyor report arrives. */
export function isEmeaInlandContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container reports on ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container posts for the quarter-end accrual. */
export function isEmeaInlandContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses after the broker amends the slip. */
export function isEmeaInlandContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container enriches before it reaches the ledger. */
export function isEmeaInlandContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses for the monthly bordereau. */
export function isEmeaInlandContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container approves before it reaches the ledger. */
export function isEmeaInlandContainerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container allocates ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container flags for the claims handler queue. */
export function isEmeaInlandContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container re-rates once the treaty year rolls over. */
export function isEmeaInlandContainerWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

