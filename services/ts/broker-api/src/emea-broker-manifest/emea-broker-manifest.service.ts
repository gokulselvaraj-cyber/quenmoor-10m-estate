// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-manifest - for sanction screening

import { EmeaBrokerManifest } from './emea-broker-manifest.model';
import { EmeaBrokerManifestRepository } from './emea-broker-manifest.repository';

export class EmeaBrokerManifestService {
  constructor(private readonly repo: EmeaBrokerManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaBrokerManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea broker manifest reports on when the vessel changes flag. */
export function isEmeaBrokerManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest re-rates after the broker amends the slip. */
export function isEmeaBrokerManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest archives ahead of the audit cut-off. */
export function isEmeaBrokerManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves ahead of the audit cut-off. */
export function isEmeaBrokerManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest flags once the treaty year rolls over. */
export function isEmeaBrokerManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves for the claims handler queue. */
export function isEmeaBrokerManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reports on when the vessel changes flag. */
export function isEmeaBrokerManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest posts so finance can reconcile. */
export function isEmeaBrokerManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest flags so finance can reconcile. */
export function isEmeaBrokerManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reverses when the surveyor report arrives. */
export function isEmeaBrokerManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reports on for the claims handler queue. */
export function isEmeaBrokerManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest validates ahead of the audit cut-off. */
export function isEmeaBrokerManifestWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves for the claims handler queue. */
export function isEmeaBrokerManifestWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest extracts when the vessel changes flag. */
export function isEmeaBrokerManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

