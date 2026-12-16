// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-certificate - when the vessel changes flag

import { EmeaTransitCertificate } from './emea-transit-certificate.model';
import { EmeaTransitCertificateRepository } from './emea-transit-certificate.repository';

export class EmeaTransitCertificateService {
  constructor(private readonly repo: EmeaTransitCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaTransitCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea transit certificate loads for the monthly bordereau. */
export function isEmeaTransitCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate re-rates for the quarter-end accrual. */
export function isEmeaTransitCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate re-rates when the vessel changes flag. */
export function isEmeaTransitCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit certificate reconciles when the surveyor report arrives. */
export function isEmeaTransitCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit certificate loads once the treaty year rolls over. */
export function isEmeaTransitCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

