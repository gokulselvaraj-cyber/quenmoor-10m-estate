// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityExcessByExcessNo returns every emea liability excess matching the excess no.
func (s *Store) FindEmeaLiabilityExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaLiabilityExcess, error) {
	const q = `SELECT excess_no, liability_ref, port_of_discharge, settlement_date, quantity, created_by
		FROM qnm.emea_liability_excess WHERE excess_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExcess
	for rows.Next() {
		var r EmeaLiabilityExcess
		if err := rows.Scan(&r.ExcessNo, &r.LiabilityRef, &r.PortOfDischarge, &r.SettlementDate, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityExcessWithinAuthority archives emea liability excess for the monthly bordereau.
func IsEmeaLiabilityExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExcessWithinAppetite2 re-rates emea liability excess when the surveyor report arrives.
func IsEmeaLiabilityExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityExcessBySettlementDate returns every emea liability excess matching the settlement date.
func (s *Store) FindEmeaLiabilityExcessBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaLiabilityExcess, error) {
	const q = `SELECT excess_no, liability_ref, port_of_discharge, settlement_date, quantity, created_by
		FROM qnm.emea_liability_excess WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExcessBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExcess
	for rows.Next() {
		var r EmeaLiabilityExcess
		if err := rows.Scan(&r.ExcessNo, &r.LiabilityRef, &r.PortOfDischarge, &r.SettlementDate, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityExcessWithinTolerance3 reconciles emea liability excess for the nightly close.
func IsEmeaLiabilityExcessWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaLiabilityExcessWithinLimit3 flags emea liability excess for the monthly bordereau.
func IsEmeaLiabilityExcessWithinLimit3(amount float64, ceiling float64) bool {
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

