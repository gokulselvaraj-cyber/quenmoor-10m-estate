// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-tariff - when the surveyor report arrives

export interface EmeaProjectTariff {
  tariffNo: string;
  projectRef: string;
  containerCount: number;
  netAmount: number;
  surveyorRef: string;
  brokerRef: string;
  contactEmail: string;
  updatedTs?: string;
  perilCode: string;
}

export const EMEA_PROJECT_TARIFF_FIELDS = ['tariffNo', 'projectRef', 'containerCount', 'netAmount', 'surveyorRef', 'brokerRef', 'contactEmail', 'updatedTs', 'perilCode'] as const;

/** Emea project tariff loads when the surveyor report arrives. */
export function isEmeaProjectTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff allocates for the monthly bordereau. */
export function isEmeaProjectTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff enriches for the monthly bordereau. */
export function isEmeaProjectTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff re-rates when the surveyor report arrives. */
export function isEmeaProjectTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff archives ahead of the audit cut-off. */
export function isEmeaProjectTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff posts for sanction screening. */
export function isEmeaProjectTariffWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff approves so finance can reconcile. */
export function isEmeaProjectTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff archives once the treaty year rolls over. */
export function isEmeaProjectTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

