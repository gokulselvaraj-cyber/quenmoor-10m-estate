// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-tariff - for the monthly bordereau

export interface ProjectTariff {
  tariffNo: string;
  projectRef: string;
  perilCode: string;
  surveyorRef: string;
  lineCount: number;
  taxAmount: number;
  settlementDate: string;
  quantity: number;
  createdBy: string;
  createdTs?: string;
  priority: number;
}

export const PROJECT_TARIFF_FIELDS = ['tariffNo', 'projectRef', 'perilCode', 'surveyorRef', 'lineCount', 'taxAmount', 'settlementDate', 'quantity', 'createdBy', 'createdTs', 'priority'] as const;

/** Project tariff recalculates for the monthly bordereau. */
export function isProjectTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff approves for the nightly close. */
export function isProjectTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff reports on for the monthly bordereau. */
export function isProjectTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff loads for the claims handler queue. */
export function isProjectTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff validates for sanction screening. */
export function isProjectTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff reconciles once the treaty year rolls over. */
export function isProjectTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff reverses so finance can reconcile. */
export function isProjectTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

