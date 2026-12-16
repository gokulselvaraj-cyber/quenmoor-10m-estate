// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreAccumulationByAccumulationNo returns every offshore accumulation matching the accumulation no.
func (s *Store) FindOffshoreAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]OffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name
		FROM qnm.offshore_accumulation WHERE accumulation_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAccumulation
	for rows.Next() {
		var r OffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.CargoClass, &r.SurveyorRef, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreAccumulationByOffshoreRef returns every offshore accumulation matching the offshore ref.
func (s *Store) FindOffshoreAccumulationByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name
		FROM qnm.offshore_accumulation WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAccumulationByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAccumulation
	for rows.Next() {
		var r OffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.CargoClass, &r.SurveyorRef, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAccumulationWithinAppetite4 recalculates offshore accumulation ahead of the audit cut-off.
func IsOffshoreAccumulationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority5 reports on offshore accumulation for the nightly close.
func IsOffshoreAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit3 posts offshore accumulation ahead of the audit cut-off.
func IsOffshoreAccumulationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindOffshoreAccumulationByInsuredName returns every offshore accumulation matching the insured name.
func (s *Store) FindOffshoreAccumulationByInsuredName(ctx context.Context, insuredName string) ([]OffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name
		FROM qnm.offshore_accumulation WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAccumulationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAccumulation
	for rows.Next() {
		var r OffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.CargoClass, &r.SurveyorRef, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreAccumulationByStatusCode returns every offshore accumulation matching the status code.
func (s *Store) FindOffshoreAccumulationByStatusCode(ctx context.Context, statusCode string) ([]OffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name
		FROM qnm.offshore_accumulation WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAccumulationByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAccumulation
	for rows.Next() {
		var r OffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.CargoClass, &r.SurveyorRef, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAccumulationWithinAppetite5 reconciles offshore accumulation before it reaches the ledger.
func IsOffshoreAccumulationWithinAppetite5(amount float64, ceiling float64) bool {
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

