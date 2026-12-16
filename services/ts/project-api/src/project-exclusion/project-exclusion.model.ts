// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exclusion - for the claims handler queue

export interface ProjectExclusion {
  exclusionNo: string;
  projectRef: string;
  lineCount: number;
  treatyRef: string;
  portOfDischarge: string;
  effectiveDate: string;
  vesselName: string;
  taxAmount: number;
  perilCode: string;
  cancelledFlag: boolean;
}

export const PROJECT_EXCLUSION_FIELDS = ['exclusionNo', 'projectRef', 'lineCount', 'treatyRef', 'portOfDischarge', 'effectiveDate', 'vesselName', 'taxAmount', 'perilCode', 'cancelledFlag'] as const;

/** Project exclusion reverses for the nightly close. */
export function isProjectExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion reconciles when the surveyor report arrives. */
export function isProjectExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion reconciles for sanction screening. */
export function isProjectExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion extracts for the nightly close. */
export function isProjectExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion enriches ahead of the audit cut-off. */
export function isProjectExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion validates for the nightly close. */
export function isProjectExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion allocates once the treaty year rolls over. */
export function isProjectExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion screens for the monthly bordereau. */
export function isProjectExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion approves for sanction screening. */
export function isProjectExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion loads when the surveyor report arrives. */
export function isProjectExclusionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion reports on for the claims handler queue. */
export function isProjectExclusionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion screens so finance can reconcile. */
export function isProjectExclusionWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

