// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerSlipBySlipNo returns every broker slip matching the slip no.
func (s *Store) FindBrokerSlipBySlipNo(ctx context.Context, slipNo string) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE slip_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerSlipWithinLimit2 flags broker slip once the treaty year rolls over.
func IsBrokerSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerSlipWithinAppetite4 reconciles broker slip after the broker amends the slip.
func IsBrokerSlipWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerSlipWithinAuthority4 posts broker slip for the quarter-end accrual.
func IsBrokerSlipWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindBrokerSlipByExpiryDate returns every broker slip matching the expiry date.
func (s *Store) FindBrokerSlipByExpiryDate(ctx context.Context, expiryDate time.Time) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSlipBySlipNo2 returns every broker slip matching the slip no.
func (s *Store) FindBrokerSlipBySlipNo2(ctx context.Context, slipNo string) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE slip_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSlipByVesselName returns every broker slip matching the vessel name.
func (s *Store) FindBrokerSlipByVesselName(ctx context.Context, vesselName string) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipByVesselName: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSlipByStatusCode returns every broker slip matching the status code.
func (s *Store) FindBrokerSlipByStatusCode(ctx context.Context, statusCode string) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE status_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSlipByStatusCode2 returns every broker slip matching the status code.
func (s *Store) FindBrokerSlipByStatusCode2(ctx context.Context, statusCode string) ([]BrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code
		FROM qnm.broker_slip WHERE status_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSlipByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []BrokerSlip
	for rows.Next() {
		var r BrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.PortOfLoading, &r.DeductibleAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

