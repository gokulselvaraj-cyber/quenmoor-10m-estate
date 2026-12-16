// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-manifest - once the treaty year rolls over

import { BrokerManifest } from './broker-manifest.model';
import { BrokerManifestRepository } from './broker-manifest.repository';

export class BrokerManifestService {
  constructor(private readonly repo: BrokerManifestRepository) {}

  async lookup(manifestNo: string): Promise<BrokerManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Broker manifest validates when the vessel changes flag. */
export function isBrokerManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker manifest approves before it reaches the ledger. */
export function isBrokerManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest validates before it reaches the ledger. */
export function isBrokerManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest recalculates for sanction screening. */
export function isBrokerManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest archives for the claims handler queue. */
export function isBrokerManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest recalculates so finance can reconcile. */
export function isBrokerManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest archives for sanction screening. */
export function isBrokerManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker manifest allocates so finance can reconcile. */
export function isBrokerManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest screens for the claims handler queue. */
export function isBrokerManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest reports on once the treaty year rolls over. */
export function isBrokerManifestWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

