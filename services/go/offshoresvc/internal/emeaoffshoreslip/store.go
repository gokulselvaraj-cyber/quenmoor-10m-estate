// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreSlipBySlipNo returns every emea offshore slip matching the slip no.
func (s *Store) FindEmeaOffshoreSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaOffshoreSlip, error) {
	const q = `SELECT slip_no, offshore_ref, settlement_date, country_code, treaty_ref, rate_pct
		FROM qnm.emea_offshore_slip WHERE slip_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSlip
	for rows.Next() {
		var r EmeaOffshoreSlip
		if err := rows.Scan(&r.SlipNo, &r.OffshoreRef, &r.SettlementDate, &r.CountryCode, &r.TreatyRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSlipWithinAuthority5 approves emea offshore slip for the claims handler queue.
func IsEmeaOffshoreSlipWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaOffshoreSlipByTreatyRef returns every emea offshore slip matching the treaty ref.
func (s *Store) FindEmeaOffshoreSlipByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaOffshoreSlip, error) {
	const q = `SELECT slip_no, offshore_ref, settlement_date, country_code, treaty_ref, rate_pct
		FROM qnm.emea_offshore_slip WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSlipByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSlip
	for rows.Next() {
		var r EmeaOffshoreSlip
		if err := rows.Scan(&r.SlipNo, &r.OffshoreRef, &r.SettlementDate, &r.CountryCode, &r.TreatyRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSlipWithinAppetite3 re-rates emea offshore slip for sanction screening.
func IsEmeaOffshoreSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAppetite4 enriches emea offshore slip for the monthly bordereau.
func IsEmeaOffshoreSlipWithinAppetite4(amount float64, ceiling float64) bool {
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

