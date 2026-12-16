// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectBinderByBinderNo returns every project binder matching the binder no.
func (s *Store) FindProjectBinderByBinderNo(ctx context.Context, binderNo string) ([]ProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref
		FROM qnm.project_binder WHERE binder_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectBinder
	for rows.Next() {
		var r ProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.VesselName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectBinderByCargoClass returns every project binder matching the cargo class.
func (s *Store) FindProjectBinderByCargoClass(ctx context.Context, cargoClass string) ([]ProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref
		FROM qnm.project_binder WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBinderByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ProjectBinder
	for rows.Next() {
		var r ProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.VesselName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectBinderWithinAppetite recalculates project binder for the monthly bordereau.
func IsProjectBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// FindProjectBinderByCargoClass2 returns every project binder matching the cargo class.
func (s *Store) FindProjectBinderByCargoClass2(ctx context.Context, cargoClass string) ([]ProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref
		FROM qnm.project_binder WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBinderByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []ProjectBinder
	for rows.Next() {
		var r ProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.VesselName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectBinderWithinLimit2 enriches project binder for the monthly bordereau.
func IsProjectBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectBinderWithinAppetite2 archives project binder when the vessel changes flag.
func IsProjectBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindProjectBinderByInsuredName returns every project binder matching the insured name.
func (s *Store) FindProjectBinderByInsuredName(ctx context.Context, insuredName string) ([]ProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref
		FROM qnm.project_binder WHERE insured_name = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBinderByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ProjectBinder
	for rows.Next() {
		var r ProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.VesselName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectBinderWithinAuthority2 posts project binder for the monthly bordereau.
func IsProjectBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectBinderByInsuredName2 returns every project binder matching the insured name.
func (s *Store) FindProjectBinderByInsuredName2(ctx context.Context, insuredName string) ([]ProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref
		FROM qnm.project_binder WHERE insured_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBinderByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []ProjectBinder
	for rows.Next() {
		var r ProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.VesselName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

