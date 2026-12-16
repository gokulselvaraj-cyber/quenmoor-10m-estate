// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-inspection - for sanction screening

import { MarineInspection } from './marine-inspection.model';
import { MarineInspectionRepository } from './marine-inspection.repository';

export class MarineInspectionService {
  constructor(private readonly repo: MarineInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<MarineInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Marine inspection archives so finance can reconcile. */
export function isMarineInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine inspection archives for sanction screening. */
export function isMarineInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine inspection flags when the vessel changes flag. */
export function isMarineInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine inspection reconciles when the vessel changes flag. */
export function isMarineInspectionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine inspection enriches when the surveyor report arrives. */
export function isMarineInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection enriches for the claims handler queue. */
export function isMarineInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine inspection extracts before it reaches the ledger. */
export function isMarineInspectionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection recalculates ahead of the audit cut-off. */
export function isMarineInspectionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection approves once the treaty year rolls over. */
export function isMarineInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

