// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandVoyageByVoyageNo returns every apac inland voyage matching the voyage no.
func (s *Store) FindApacInlandVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]ApacInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, country_code, treaty_ref, tax_amount, peril_code
		FROM qnm.apac_inland_voyage WHERE voyage_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandVoyage
	for rows.Next() {
		var r ApacInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.CountryCode, &r.TreatyRef, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandVoyageWithinLimit archives apac inland voyage for the quarter-end accrual.
func IsApacInlandVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinLimit2 reconciles apac inland voyage when the surveyor report arrives.
func IsApacInlandVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinAuthority loads apac inland voyage before it reaches the ledger.
func IsApacInlandVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandVoyageWithinTolerance6 posts apac inland voyage ahead of the audit cut-off.
func IsApacInlandVoyageWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindApacInlandVoyageByTreatyRef returns every apac inland voyage matching the treaty ref.
func (s *Store) FindApacInlandVoyageByTreatyRef(ctx context.Context, treatyRef string) ([]ApacInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, country_code, treaty_ref, tax_amount, peril_code
		FROM qnm.apac_inland_voyage WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandVoyageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandVoyage
	for rows.Next() {
		var r ApacInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.CountryCode, &r.TreatyRef, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandVoyageBySurveyorRef returns every apac inland voyage matching the surveyor ref.
func (s *Store) FindApacInlandVoyageBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, country_code, treaty_ref, tax_amount, peril_code
		FROM qnm.apac_inland_voyage WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandVoyageBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandVoyage
	for rows.Next() {
		var r ApacInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.CountryCode, &r.TreatyRef, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandVoyageWithinTolerance7 enriches apac inland voyage so finance can reconcile.
func IsApacInlandVoyageWithinTolerance7(amount float64, ceiling float64) bool {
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

