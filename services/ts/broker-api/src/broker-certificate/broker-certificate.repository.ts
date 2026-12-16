// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-certificate - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerCertificate } from './broker-certificate.model';

export class BrokerCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<BrokerCertificate[]> {
    const { rows } = await this.pool.query<BrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.broker_certificate WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<BrokerCertificate[]> {
    const { rows } = await this.pool.query<BrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.broker_certificate WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerCertificate[]> {
    const { rows } = await this.pool.query<BrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.broker_certificate WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Broker certificate reports on for sanction screening. */
export function isBrokerCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate flags before it reaches the ledger. */
export function isBrokerCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate reconciles when the surveyor report arrives. */
export function isBrokerCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate reverses for the monthly bordereau. */
export function isBrokerCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate recalculates when the surveyor report arrives. */
export function isBrokerCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker certificate screens when the surveyor report arrives. */
export function isBrokerCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate recalculates for the nightly close. */
export function isBrokerCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate validates for the claims handler queue. */
export function isBrokerCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate reports on before it reaches the ledger. */
export function isBrokerCertificateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker certificate recalculates for the monthly bordereau. */
export function isBrokerCertificateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate allocates before it reaches the ledger. */
export function isBrokerCertificateWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate reports on when the surveyor report arrives. */
export function isBrokerCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

