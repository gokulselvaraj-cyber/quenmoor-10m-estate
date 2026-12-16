// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCommissionByCommissionNo returns every broker commission matching the commission no.
func (s *Store) FindBrokerCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE commission_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCommissionWithinTolerance2 reports on broker commission before it reaches the ledger.
func IsBrokerCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindBrokerCommissionByGrossAmount returns every broker commission matching the gross amount.
func (s *Store) FindBrokerCommissionByGrossAmount(ctx context.Context, grossAmount float64) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCommissionByReserveAmount returns every broker commission matching the reserve amount.
func (s *Store) FindBrokerCommissionByReserveAmount(ctx context.Context, reserveAmount float64) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCommissionByCargoClass returns every broker commission matching the cargo class.
func (s *Store) FindBrokerCommissionByCargoClass(ctx context.Context, cargoClass string) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCommissionByCargoClass2 returns every broker commission matching the cargo class.
func (s *Store) FindBrokerCommissionByCargoClass2(ctx context.Context, cargoClass string) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCommissionByReserveAmount2 returns every broker commission matching the reserve amount.
func (s *Store) FindBrokerCommissionByReserveAmount2(ctx context.Context, reserveAmount float64) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCommissionWithinTolerance3 loads broker commission for the claims handler queue.
func IsBrokerCommissionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerCommissionByCommissionNo2 returns every broker commission matching the commission no.
func (s *Store) FindBrokerCommissionByCommissionNo2(ctx context.Context, commissionNo string) ([]BrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority
		FROM qnm.broker_commission WHERE commission_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCommissionByCommissionNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCommission
	for rows.Next() {
		var r BrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.ReserveAmount, &r.CountryCode, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

