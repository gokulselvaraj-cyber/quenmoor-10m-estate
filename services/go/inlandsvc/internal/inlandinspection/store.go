// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandInspectionByInspectionNo returns every inland inspection matching the inspection no.
func (s *Store) FindInlandInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]InlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount
		FROM qnm.inland_inspection WHERE inspection_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandInspection
	for rows.Next() {
		var r InlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.CountryCode, &r.ReserveAmount, &r.SumInsured, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInspectionBySumInsured returns every inland inspection matching the sum insured.
func (s *Store) FindInlandInspectionBySumInsured(ctx context.Context, sumInsured float64) ([]InlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount
		FROM qnm.inland_inspection WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInspectionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []InlandInspection
	for rows.Next() {
		var r InlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.CountryCode, &r.ReserveAmount, &r.SumInsured, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInspectionWithinAppetite3 validates inland inspection once the treaty year rolls over.
func IsInlandInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandInspectionWithinAuthority5 approves inland inspection ahead of the audit cut-off.
func IsInlandInspectionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandInspectionWithinAppetite4 archives inland inspection before it reaches the ledger.
func IsInlandInspectionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindInlandInspectionByStatusCode returns every inland inspection matching the status code.
func (s *Store) FindInlandInspectionByStatusCode(ctx context.Context, statusCode string) ([]InlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount
		FROM qnm.inland_inspection WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInspectionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandInspection
	for rows.Next() {
		var r InlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.CountryCode, &r.ReserveAmount, &r.SumInsured, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

