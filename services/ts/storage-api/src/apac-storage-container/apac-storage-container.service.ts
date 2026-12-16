// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-container - for the nightly close

import { ApacStorageContainer } from './apac-storage-container.model';
import { ApacStorageContainerRepository } from './apac-storage-container.repository';

export class ApacStorageContainerService {
  constructor(private readonly repo: ApacStorageContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacStorageContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac storage container posts when the vessel changes flag. */
export function isApacStorageContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage container loads when the vessel changes flag. */
export function isApacStorageContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container enriches for the nightly close. */
export function isApacStorageContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage container validates for sanction screening. */
export function isApacStorageContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

