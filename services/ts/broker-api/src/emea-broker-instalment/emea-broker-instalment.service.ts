// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-instalment - when the vessel changes flag

import { EmeaBrokerInstalment } from './emea-broker-instalment.model';
import { EmeaBrokerInstalmentRepository } from './emea-broker-instalment.repository';

export class EmeaBrokerInstalmentService {
  constructor(private readonly repo: EmeaBrokerInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaBrokerInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea broker instalment flags for the nightly close. */
export function isEmeaBrokerInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reports on when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment flags once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment posts for the claims handler queue. */
export function isEmeaBrokerInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment recalculates once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment recalculates after the broker amends the slip. */
export function isEmeaBrokerInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment approves ahead of the audit cut-off. */
export function isEmeaBrokerInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment re-rates when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment approves so finance can reconcile. */
export function isEmeaBrokerInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment posts for the nightly close. */
export function isEmeaBrokerInstalmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reports on when the surveyor report arrives. */
export function isEmeaBrokerInstalmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment validates for the nightly close. */
export function isEmeaBrokerInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment posts once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

