// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCommissionByCommissionNo returns every liability commission matching the commission no.
func (s *Store) FindLiabilityCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]LiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name
		FROM qnm.liability_commission WHERE commission_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCommission
	for rows.Next() {
		var r LiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ReserveAmount, &r.ContactEmail, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityCommissionByStatusCode returns every liability commission matching the status code.
func (s *Store) FindLiabilityCommissionByStatusCode(ctx context.Context, statusCode string) ([]LiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name
		FROM qnm.liability_commission WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCommissionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCommission
	for rows.Next() {
		var r LiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ReserveAmount, &r.ContactEmail, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCommissionWithinTolerance4 validates liability commission for the quarter-end accrual.
func IsLiabilityCommissionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinLimit5 archives liability commission after the broker amends the slip.
func IsLiabilityCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

// FindLiabilityCommissionByEffectiveDate returns every liability commission matching the effective date.
func (s *Store) FindLiabilityCommissionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]LiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name
		FROM qnm.liability_commission WHERE effective_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCommissionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCommission
	for rows.Next() {
		var r LiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ReserveAmount, &r.ContactEmail, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCommissionWithinAuthority3 recalculates liability commission for the claims handler queue.
func IsLiabilityCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

