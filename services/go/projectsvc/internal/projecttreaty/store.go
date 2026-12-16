// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projecttreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectTreatyByTreatyNo returns every project treaty matching the treaty no.
func (s *Store) FindProjectTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]ProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code
		FROM qnm.project_treaty WHERE treaty_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectTreaty
	for rows.Next() {
		var r ProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.Remarks, &r.ContainerCount, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectTreatyWithinTolerance4 re-rates project treaty when the surveyor report arrives.
func IsProjectTreatyWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindProjectTreatyByProjectRef returns every project treaty matching the project ref.
func (s *Store) FindProjectTreatyByProjectRef(ctx context.Context, projectRef string) ([]ProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code
		FROM qnm.project_treaty WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTreatyByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectTreaty
	for rows.Next() {
		var r ProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.Remarks, &r.ContainerCount, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectTreatyWithinLimit3 flags project treaty when the vessel changes flag.
func IsProjectTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectTreatyWithinLimit4 recalculates project treaty ahead of the audit cut-off.
func IsProjectTreatyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsProjectTreatyWithinAuthority5 posts project treaty for the monthly bordereau.
func IsProjectTreatyWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindProjectTreatyByTreatyNo2 returns every project treaty matching the treaty no.
func (s *Store) FindProjectTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]ProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code
		FROM qnm.project_treaty WHERE treaty_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectTreaty
	for rows.Next() {
		var r ProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.Remarks, &r.ContainerCount, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectTreatyWithinAuthority6 flags project treaty for the quarter-end accrual.
func IsProjectTreatyWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsProjectTreatyWithinTolerance5 approves project treaty when the vessel changes flag.
func IsProjectTreatyWithinTolerance5(amount float64, ceiling float64) bool {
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

