// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-bordereau - for the monthly bordereau

import { ApacBrokerBordereau } from './apac-broker-bordereau.model';
import { ApacBrokerBordereauRepository } from './apac-broker-bordereau.repository';

export class ApacBrokerBordereauService {
  constructor(private readonly repo: ApacBrokerBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacBrokerBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac broker bordereau approves for the claims handler queue. */
export function isApacBrokerBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau flags when the vessel changes flag. */
export function isApacBrokerBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on so finance can reconcile. */
export function isApacBrokerBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau enriches so finance can reconcile. */
export function isApacBrokerBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on for sanction screening. */
export function isApacBrokerBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau loads when the vessel changes flag. */
export function isApacBrokerBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau flags for the monthly bordereau. */
export function isApacBrokerBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reverses when the surveyor report arrives. */
export function isApacBrokerBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau recalculates so finance can reconcile. */
export function isApacBrokerBordereauWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reconciles before it reaches the ledger. */
export function isApacBrokerBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau extracts for the claims handler queue. */
export function isApacBrokerBordereauWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau recalculates so finance can reconcile. */
export function isApacBrokerBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on before it reaches the ledger. */
export function isApacBrokerBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau posts when the vessel changes flag. */
export function isApacBrokerBordereauWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on after the broker amends the slip. */
export function isApacBrokerBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

