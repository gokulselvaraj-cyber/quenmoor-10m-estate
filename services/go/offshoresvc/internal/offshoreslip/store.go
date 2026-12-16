// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreSlipBySlipNo returns every offshore slip matching the slip no.
func (s *Store) FindOffshoreSlipBySlipNo(ctx context.Context, slipNo string) ([]OffshoreSlip, error) {
	const q = `SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name
		FROM qnm.offshore_slip WHERE slip_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSlip
	for rows.Next() {
		var r OffshoreSlip
		if err := rows.Scan(&r.SlipNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreSlipWithinAppetite posts offshore slip when the vessel changes flag.
func IsOffshoreSlipWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsOffshoreSlipWithinLimit5 re-rates offshore slip for the quarter-end accrual.
func IsOffshoreSlipWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindOffshoreSlipByReserveAmount returns every offshore slip matching the reserve amount.
func (s *Store) FindOffshoreSlipByReserveAmount(ctx context.Context, reserveAmount float64) ([]OffshoreSlip, error) {
	const q = `SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name
		FROM qnm.offshore_slip WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSlipByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSlip
	for rows.Next() {
		var r OffshoreSlip
		if err := rows.Scan(&r.SlipNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSlipByStatusCode returns every offshore slip matching the status code.
func (s *Store) FindOffshoreSlipByStatusCode(ctx context.Context, statusCode string) ([]OffshoreSlip, error) {
	const q = `SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name
		FROM qnm.offshore_slip WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSlipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSlip
	for rows.Next() {
		var r OffshoreSlip
		if err := rows.Scan(&r.SlipNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

