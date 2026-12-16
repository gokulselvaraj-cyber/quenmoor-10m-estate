// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceBordereauByBordereauNo returns every reinsurance bordereau matching the bordereau no.
func (s *Store) FindReinsuranceBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]ReinsuranceBordereau, error) {
	const q = `SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name
		FROM qnm.reinsurance_bordereau WHERE bordereau_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBordereau
	for rows.Next() {
		var r ReinsuranceBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ReinsuranceRef, &r.CreatedBy, &r.CancelledFlag, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceBordereauByDeductibleAmount returns every reinsurance bordereau matching the deductible amount.
func (s *Store) FindReinsuranceBordereauByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ReinsuranceBordereau, error) {
	const q = `SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name
		FROM qnm.reinsurance_bordereau WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBordereauByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBordereau
	for rows.Next() {
		var r ReinsuranceBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ReinsuranceRef, &r.CreatedBy, &r.CancelledFlag, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceBordereauBySurveyorRef returns every reinsurance bordereau matching the surveyor ref.
func (s *Store) FindReinsuranceBordereauBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsuranceBordereau, error) {
	const q = `SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name
		FROM qnm.reinsurance_bordereau WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBordereauBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBordereau
	for rows.Next() {
		var r ReinsuranceBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ReinsuranceRef, &r.CreatedBy, &r.CancelledFlag, &r.SurveyorRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceBordereauWithinAppetite2 extracts reinsurance bordereau before it reaches the ledger.
func IsReinsuranceBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceBordereauWithinTolerance6 recalculates reinsurance bordereau when the vessel changes flag.
func IsReinsuranceBordereauWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

