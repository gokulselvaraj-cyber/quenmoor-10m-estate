// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokertariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerTariffByTariffNo returns every broker tariff matching the tariff no.
func (s *Store) FindBrokerTariffByTariffNo(ctx context.Context, tariffNo string) ([]BrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count
		FROM qnm.broker_tariff WHERE tariff_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerTariff
	for rows.Next() {
		var r BrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ReserveAmount, &r.Quantity, &r.ContactEmail, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerTariffWithinTolerance approves broker tariff for the nightly close.
func IsBrokerTariffWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsBrokerTariffWithinAppetite3 reconciles broker tariff after the broker amends the slip.
func IsBrokerTariffWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindBrokerTariffByPriority returns every broker tariff matching the priority.
func (s *Store) FindBrokerTariffByPriority(ctx context.Context, priority int) ([]BrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count
		FROM qnm.broker_tariff WHERE priority = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTariffByPriority: %w", err)
	}
	defer rows.Close()
	var out []BrokerTariff
	for rows.Next() {
		var r BrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ReserveAmount, &r.Quantity, &r.ContactEmail, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerTariffByCreatedTs returns every broker tariff matching the created ts.
func (s *Store) FindBrokerTariffByCreatedTs(ctx context.Context, createdTs time.Time) ([]BrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count
		FROM qnm.broker_tariff WHERE created_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTariffByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerTariff
	for rows.Next() {
		var r BrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ReserveAmount, &r.Quantity, &r.ContactEmail, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerTariffWithinLimit2 approves broker tariff for the claims handler queue.
func IsBrokerTariffWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindBrokerTariffByBrokerRef returns every broker tariff matching the broker ref.
func (s *Store) FindBrokerTariffByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerTariff, error) {
	const q = `SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count
		FROM qnm.broker_tariff WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTariffByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerTariff
	for rows.Next() {
		var r BrokerTariff
		if err := rows.Scan(&r.TariffNo, &r.BrokerRef, &r.ReserveAmount, &r.Quantity, &r.ContactEmail, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

