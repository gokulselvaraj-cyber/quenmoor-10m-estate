// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-certificate - ahead of the audit cut-off

import { EmeaBrokerCertificate } from './emea-broker-certificate.model';
import { EmeaBrokerCertificateRepository } from './emea-broker-certificate.repository';

export class EmeaBrokerCertificateService {
  constructor(private readonly repo: EmeaBrokerCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaBrokerCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea broker certificate archives for sanction screening. */
export function isEmeaBrokerCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate posts when the surveyor report arrives. */
export function isEmeaBrokerCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate posts for the claims handler queue. */
export function isEmeaBrokerCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate validates when the vessel changes flag. */
export function isEmeaBrokerCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate loads ahead of the audit cut-off. */
export function isEmeaBrokerCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate screens so finance can reconcile. */
export function isEmeaBrokerCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate validates for the nightly close. */
export function isEmeaBrokerCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

