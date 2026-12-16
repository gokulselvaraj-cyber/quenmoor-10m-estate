// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-warranty - for the claims handler queue

export interface ProjectWarranty {
  warrantyNo: string;
  projectRef: string;
  cancelledFlag: boolean;
  createdBy: string;
  priority: number;
  reserveAmount: number;
  statusCode: string;
  sumInsured: number;
  countryCode: string;
  contactEmail: string;
  settlementDate: string;
  quantity: number;
  voyageRef: string;
  lineCount: number;
}

export const PROJECT_WARRANTY_FIELDS = ['warrantyNo', 'projectRef', 'cancelledFlag', 'createdBy', 'priority', 'reserveAmount', 'statusCode', 'sumInsured', 'countryCode', 'contactEmail', 'settlementDate', 'quantity', 'voyageRef', 'lineCount'] as const;

/** Project warranty recalculates once the treaty year rolls over. */
export function isProjectWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project warranty allocates ahead of the audit cut-off. */
export function isProjectWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project warranty re-rates when the surveyor report arrives. */
export function isProjectWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty posts for sanction screening. */
export function isProjectWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty allocates when the surveyor report arrives. */
export function isProjectWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty posts after the broker amends the slip. */
export function isProjectWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project warranty screens for the claims handler queue. */
export function isProjectWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project warranty re-rates once the treaty year rolls over. */
export function isProjectWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty approves for the claims handler queue. */
export function isProjectWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty approves for the monthly bordereau. */
export function isProjectWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

