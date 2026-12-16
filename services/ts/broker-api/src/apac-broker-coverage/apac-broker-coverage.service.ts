// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-coverage - when the vessel changes flag

import { ApacBrokerCoverage } from './apac-broker-coverage.model';
import { ApacBrokerCoverageRepository } from './apac-broker-coverage.repository';

export class ApacBrokerCoverageService {
  constructor(private readonly repo: ApacBrokerCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacBrokerCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac broker coverage allocates for the nightly close. */
export function isApacBrokerCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage posts when the vessel changes flag. */
export function isApacBrokerCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage loads ahead of the audit cut-off. */
export function isApacBrokerCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage screens when the vessel changes flag. */
export function isApacBrokerCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage enriches when the surveyor report arrives. */
export function isApacBrokerCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage archives when the vessel changes flag. */
export function isApacBrokerCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage re-rates for the claims handler queue. */
export function isApacBrokerCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates when the vessel changes flag. */
export function isApacBrokerCoverageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage reverses for the monthly bordereau. */
export function isApacBrokerCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage recalculates so finance can reconcile. */
export function isApacBrokerCoverageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage archives when the surveyor report arrives. */
export function isApacBrokerCoverageWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage allocates before it reaches the ledger. */
export function isApacBrokerCoverageWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage re-rates before it reaches the ledger. */
export function isApacBrokerCoverageWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker coverage validates after the broker amends the slip. */
export function isApacBrokerCoverageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker coverage allocates after the broker amends the slip. */
export function isApacBrokerCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

