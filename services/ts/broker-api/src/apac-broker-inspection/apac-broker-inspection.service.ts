// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-inspection - when the surveyor report arrives

import { ApacBrokerInspection } from './apac-broker-inspection.model';
import { ApacBrokerInspectionRepository } from './apac-broker-inspection.repository';

export class ApacBrokerInspectionService {
  constructor(private readonly repo: ApacBrokerInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacBrokerInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac broker inspection screens ahead of the audit cut-off. */
export function isApacBrokerInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection loads for sanction screening. */
export function isApacBrokerInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection loads when the surveyor report arrives. */
export function isApacBrokerInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection reconciles once the treaty year rolls over. */
export function isApacBrokerInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection recalculates before it reaches the ledger. */
export function isApacBrokerInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection re-rates when the vessel changes flag. */
export function isApacBrokerInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection approves when the surveyor report arrives. */
export function isApacBrokerInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection posts for the nightly close. */
export function isApacBrokerInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection loads for the quarter-end accrual. */
export function isApacBrokerInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection reports on for the nightly close. */
export function isApacBrokerInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection flags so finance can reconcile. */
export function isApacBrokerInspectionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection loads when the surveyor report arrives. */
export function isApacBrokerInspectionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection screens for the claims handler queue. */
export function isApacBrokerInspectionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection validates for the claims handler queue. */
export function isApacBrokerInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

