// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCommissionByCommissionNo returns every inland commission matching the commission no.
func (s *Store) FindInlandCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]InlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag
		FROM qnm.inland_commission WHERE commission_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCommission
	for rows.Next() {
		var r InlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCommissionWithinAppetite4 approves inland commission when the surveyor report arrives.
func IsInlandCommissionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinAuthority2 loads inland commission for the quarter-end accrual.
func IsInlandCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindInlandCommissionByExpiryDate returns every inland commission matching the expiry date.
func (s *Store) FindInlandCommissionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]InlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag
		FROM qnm.inland_commission WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCommissionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []InlandCommission
	for rows.Next() {
		var r InlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCommissionWithinLimit3 approves inland commission once the treaty year rolls over.
func IsInlandCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandCommissionByReserveAmount returns every inland commission matching the reserve amount.
func (s *Store) FindInlandCommissionByReserveAmount(ctx context.Context, reserveAmount float64) ([]InlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag
		FROM qnm.inland_commission WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCommissionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandCommission
	for rows.Next() {
		var r InlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCommissionWithinLimit4 recalculates inland commission ahead of the audit cut-off.
func IsInlandCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinLimit5 flags inland commission before it reaches the ledger.
func IsInlandCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinTolerance3 archives inland commission after the broker amends the slip.
func IsInlandCommissionWithinTolerance3(amount float64, ceiling float64) bool {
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

