// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-certificate - after the broker amends the slip

import { EmeaMarineCertificate } from './emea-marine-certificate.model';
import { EmeaMarineCertificateRepository } from './emea-marine-certificate.repository';

export class EmeaMarineCertificateService {
  constructor(private readonly repo: EmeaMarineCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaMarineCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea marine certificate loads when the vessel changes flag. */
export function isEmeaMarineCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate loads once the treaty year rolls over. */
export function isEmeaMarineCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate recalculates after the broker amends the slip. */
export function isEmeaMarineCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate loads once the treaty year rolls over. */
export function isEmeaMarineCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate flags for the monthly bordereau. */
export function isEmeaMarineCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate posts for the claims handler queue. */
export function isEmeaMarineCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

