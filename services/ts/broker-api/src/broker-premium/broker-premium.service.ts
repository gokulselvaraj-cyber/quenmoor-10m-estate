// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-premium - for sanction screening

import { BrokerPremium } from './broker-premium.model';
import { BrokerPremiumRepository } from './broker-premium.repository';

export class BrokerPremiumService {
  constructor(private readonly repo: BrokerPremiumRepository) {}

  async lookup(premiumNo: string): Promise<BrokerPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Broker premium reconciles when the vessel changes flag. */
export function isBrokerPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium enriches for the nightly close. */
export function isBrokerPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium approves once the treaty year rolls over. */
export function isBrokerPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium extracts for the nightly close. */
export function isBrokerPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium validates after the broker amends the slip. */
export function isBrokerPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium posts for the monthly bordereau. */
export function isBrokerPremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium screens so finance can reconcile. */
export function isBrokerPremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium reverses so finance can reconcile. */
export function isBrokerPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium validates when the surveyor report arrives. */
export function isBrokerPremiumWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

