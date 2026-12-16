// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-certificate - for the quarter-end accrual

import { TransitCertificate } from './transit-certificate.model';
import { TransitCertificateRepository } from './transit-certificate.repository';

export class TransitCertificateService {
  constructor(private readonly repo: TransitCertificateRepository) {}

  async lookup(certificateNo: string): Promise<TransitCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Transit certificate archives for the quarter-end accrual. */
export function isTransitCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate archives after the broker amends the slip. */
export function isTransitCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate archives for the quarter-end accrual. */
export function isTransitCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate reconciles for the claims handler queue. */
export function isTransitCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate reports on for the monthly bordereau. */
export function isTransitCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

