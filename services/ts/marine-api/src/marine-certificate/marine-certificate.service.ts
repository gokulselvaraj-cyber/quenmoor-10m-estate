// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-certificate - for the claims handler queue

import { MarineCertificate } from './marine-certificate.model';
import { MarineCertificateRepository } from './marine-certificate.repository';

export class MarineCertificateService {
  constructor(private readonly repo: MarineCertificateRepository) {}

  async lookup(certificateNo: string): Promise<MarineCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Marine certificate screens once the treaty year rolls over. */
export function isMarineCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate reports on for the nightly close. */
export function isMarineCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate screens when the surveyor report arrives. */
export function isMarineCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate screens for the nightly close. */
export function isMarineCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate reverses for the quarter-end accrual. */
export function isMarineCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate reconciles ahead of the audit cut-off. */
export function isMarineCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate extracts after the broker amends the slip. */
export function isMarineCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate reports on for the nightly close. */
export function isMarineCertificateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

