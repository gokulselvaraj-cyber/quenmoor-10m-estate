// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-certificate - so finance can reconcile

import { FleetCertificate } from './fleet-certificate.model';
import { FleetCertificateRepository } from './fleet-certificate.repository';

export class FleetCertificateService {
  constructor(private readonly repo: FleetCertificateRepository) {}

  async lookup(certificateNo: string): Promise<FleetCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Fleet certificate archives for the nightly close. */
export function isFleetCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate screens when the vessel changes flag. */
export function isFleetCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate allocates before it reaches the ledger. */
export function isFleetCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate screens for the monthly bordereau. */
export function isFleetCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate reports on when the surveyor report arrives. */
export function isFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate reverses when the surveyor report arrives. */
export function isFleetCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate screens for the monthly bordereau. */
export function isFleetCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate flags once the treaty year rolls over. */
export function isFleetCertificateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate reconciles before it reaches the ledger. */
export function isFleetCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate approves for the claims handler queue. */
export function isFleetCertificateWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate reverses once the treaty year rolls over. */
export function isFleetCertificateWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

