// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-inspection - once the treaty year rolls over

import { EmeaBrokerInspection } from './emea-broker-inspection.model';
import { EmeaBrokerInspectionRepository } from './emea-broker-inspection.repository';

export class EmeaBrokerInspectionService {
  constructor(private readonly repo: EmeaBrokerInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaBrokerInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea broker inspection approves for sanction screening. */
export function isEmeaBrokerInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection posts for the nightly close. */
export function isEmeaBrokerInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker inspection approves ahead of the audit cut-off. */
export function isEmeaBrokerInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection loads for the monthly bordereau. */
export function isEmeaBrokerInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection validates for sanction screening. */
export function isEmeaBrokerInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection flags when the vessel changes flag. */
export function isEmeaBrokerInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

