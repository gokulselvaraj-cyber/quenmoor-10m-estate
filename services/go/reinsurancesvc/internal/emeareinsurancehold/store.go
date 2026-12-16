// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceHoldByHoldNo returns every emea reinsurance hold matching the hold no.
func (s *Store) FindEmeaReinsuranceHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaReinsuranceHold, error) {
	const q = `SELECT hold_no, reinsurance_ref, lien_flag, settlement_date, treaty_ref, cancelled_flag
		FROM qnm.emea_reinsurance_hold WHERE hold_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceHold
	for rows.Next() {
		var r EmeaReinsuranceHold
		if err := rows.Scan(&r.HoldNo, &r.ReinsuranceRef, &r.LienFlag, &r.SettlementDate, &r.TreatyRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceHoldByHoldNo2 returns every emea reinsurance hold matching the hold no.
func (s *Store) FindEmeaReinsuranceHoldByHoldNo2(ctx context.Context, holdNo string) ([]EmeaReinsuranceHold, error) {
	const q = `SELECT hold_no, reinsurance_ref, lien_flag, settlement_date, treaty_ref, cancelled_flag
		FROM qnm.emea_reinsurance_hold WHERE hold_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceHoldByHoldNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceHold
	for rows.Next() {
		var r EmeaReinsuranceHold
		if err := rows.Scan(&r.HoldNo, &r.ReinsuranceRef, &r.LienFlag, &r.SettlementDate, &r.TreatyRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceHoldWithinAuthority5 posts emea reinsurance hold for sanction screening.
func IsEmeaReinsuranceHoldWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceHoldWithinAppetite4 loads emea reinsurance hold before it reaches the ledger.
func IsEmeaReinsuranceHoldWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

