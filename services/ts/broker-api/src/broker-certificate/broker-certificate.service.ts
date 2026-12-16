// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-certificate - before it reaches the ledger

import { BrokerCertificate } from './broker-certificate.model';
import { BrokerCertificateRepository } from './broker-certificate.repository';

export class BrokerCertificateService {
  constructor(private readonly repo: BrokerCertificateRepository) {}

  async lookup(certificateNo: string): Promise<BrokerCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Broker certificate approves once the treaty year rolls over. */
export function isBrokerCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate re-rates for the quarter-end accrual. */
export function isBrokerCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker certificate allocates so finance can reconcile. */
export function isBrokerCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate archives once the treaty year rolls over. */
export function isBrokerCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate reports on before it reaches the ledger. */
export function isBrokerCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate extracts when the surveyor report arrives. */
export function isBrokerCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate posts for the nightly close. */
export function isBrokerCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

