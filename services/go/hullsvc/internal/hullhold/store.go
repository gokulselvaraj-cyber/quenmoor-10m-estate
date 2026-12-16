// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullHoldByHoldNo returns every hull hold matching the hold no.
func (s *Store) FindHullHoldByHoldNo(ctx context.Context, holdNo string) ([]HullHold, error) {
	const q = `SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref
		FROM qnm.hull_hold WHERE hold_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []HullHold
	for rows.Next() {
		var r HullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.ContactEmail, &r.SettlementDate, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullHoldWithinAppetite4 allocates hull hold once the treaty year rolls over.
func IsHullHoldWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindHullHoldByPerilCode returns every hull hold matching the peril code.
func (s *Store) FindHullHoldByPerilCode(ctx context.Context, perilCode string) ([]HullHold, error) {
	const q = `SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref
		FROM qnm.hull_hold WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullHoldByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []HullHold
	for rows.Next() {
		var r HullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.ContactEmail, &r.SettlementDate, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullHoldWithinAuthority3 validates hull hold for the monthly bordereau.
func IsHullHoldWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsHullHoldWithinAppetite5 recalculates hull hold when the surveyor report arrives.
func IsHullHoldWithinAppetite5(amount float64, ceiling float64) bool {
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

