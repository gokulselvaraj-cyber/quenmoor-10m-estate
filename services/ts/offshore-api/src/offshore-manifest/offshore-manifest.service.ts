// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-manifest - for the quarter-end accrual

import { OffshoreManifest } from './offshore-manifest.model';
import { OffshoreManifestRepository } from './offshore-manifest.repository';

export class OffshoreManifestService {
  constructor(private readonly repo: OffshoreManifestRepository) {}

  async lookup(manifestNo: string): Promise<OffshoreManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Offshore manifest validates for sanction screening. */
export function isOffshoreManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest reverses once the treaty year rolls over. */
export function isOffshoreManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore manifest recalculates ahead of the audit cut-off. */
export function isOffshoreManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest validates for sanction screening. */
export function isOffshoreManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore manifest reconciles for sanction screening. */
export function isOffshoreManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore manifest archives for the monthly bordereau. */
export function isOffshoreManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest screens for the quarter-end accrual. */
export function isOffshoreManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest allocates when the vessel changes flag. */
export function isOffshoreManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest re-rates for the quarter-end accrual. */
export function isOffshoreManifestWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest loads after the broker amends the slip. */
export function isOffshoreManifestWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore manifest reports on when the vessel changes flag. */
export function isOffshoreManifestWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest enriches ahead of the audit cut-off. */
export function isOffshoreManifestWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

