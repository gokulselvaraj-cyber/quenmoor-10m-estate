// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-tariff - once the treaty year rolls over

export interface ApacBrokerTariff {
  tariffNo: string;
  brokerRef: string;
  expiryDate: string;
  deductibleAmount: number;
  voyageRef: string;
  effectiveDate: string;
  countryCode: string;
  portOfLoading: string;
  settlementDate: string;
  contactEmail: string;
  statusCode: string;
  surveyorRef: string;
}

export const APAC_BROKER_TARIFF_FIELDS = ['tariffNo', 'brokerRef', 'expiryDate', 'deductibleAmount', 'voyageRef', 'effectiveDate', 'countryCode', 'portOfLoading', 'settlementDate', 'contactEmail', 'statusCode', 'surveyorRef'] as const;

/** Apac broker tariff enriches when the vessel changes flag. */
export function isApacBrokerTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker tariff extracts ahead of the audit cut-off. */
export function isApacBrokerTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff extracts when the vessel changes flag. */
export function isApacBrokerTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff screens for the claims handler queue. */
export function isApacBrokerTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker tariff reconciles when the surveyor report arrives. */
export function isApacBrokerTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

