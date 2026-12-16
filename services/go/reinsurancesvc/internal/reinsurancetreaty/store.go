// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceTreatyByTreatyNo returns every reinsurance treaty matching the treaty no.
func (s *Store) FindReinsuranceTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]ReinsuranceTreaty, error) {
	const q = `SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count
		FROM qnm.reinsurance_treaty WHERE treaty_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTreaty
	for rows.Next() {
		var r ReinsuranceTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ReinsuranceRef, &r.CargoClass, &r.PerilCode, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceTreatyWithinAppetite2 screens reinsurance treaty for sanction screening.
func IsReinsuranceTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindReinsuranceTreatyByCargoClass returns every reinsurance treaty matching the cargo class.
func (s *Store) FindReinsuranceTreatyByCargoClass(ctx context.Context, cargoClass string) ([]ReinsuranceTreaty, error) {
	const q = `SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count
		FROM qnm.reinsurance_treaty WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTreatyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTreaty
	for rows.Next() {
		var r ReinsuranceTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ReinsuranceRef, &r.CargoClass, &r.PerilCode, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceTreatyWithinAuthority3 validates reinsurance treaty once the treaty year rolls over.
func IsReinsuranceTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindReinsuranceTreatyByRemarks returns every reinsurance treaty matching the remarks.
func (s *Store) FindReinsuranceTreatyByRemarks(ctx context.Context, remarks string) ([]ReinsuranceTreaty, error) {
	const q = `SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count
		FROM qnm.reinsurance_treaty WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceTreatyByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceTreaty
	for rows.Next() {
		var r ReinsuranceTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ReinsuranceRef, &r.CargoClass, &r.PerilCode, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

