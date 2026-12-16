// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-certificate - when the surveyor report arrives

import { ProjectCertificate } from './project-certificate.model';
import { ProjectCertificateRepository } from './project-certificate.repository';

export class ProjectCertificateService {
  constructor(private readonly repo: ProjectCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ProjectCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Project certificate screens before it reaches the ledger. */
export function isProjectCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate archives for sanction screening. */
export function isProjectCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate approves ahead of the audit cut-off. */
export function isProjectCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate loads when the vessel changes flag. */
export function isProjectCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate validates once the treaty year rolls over. */
export function isProjectCertificateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate reconciles for the claims handler queue. */
export function isProjectCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate posts for sanction screening. */
export function isProjectCertificateWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate flags ahead of the audit cut-off. */
export function isProjectCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate allocates once the treaty year rolls over. */
export function isProjectCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate allocates for the quarter-end accrual. */
export function isProjectCertificateWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate screens for the monthly bordereau. */
export function isProjectCertificateWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate approves when the surveyor report arrives. */
export function isProjectCertificateWithinAppetite8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate approves when the surveyor report arrives. */
export function isProjectCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

