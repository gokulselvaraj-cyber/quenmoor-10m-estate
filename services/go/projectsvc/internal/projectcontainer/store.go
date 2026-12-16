// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectContainerByContainerNo returns every project container matching the container no.
func (s *Store) FindProjectContainerByContainerNo(ctx context.Context, containerNo string) ([]ProjectContainer, error) {
	const q = `SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date
		FROM qnm.project_container WHERE container_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectContainer
	for rows.Next() {
		var r ProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Quantity, &r.ReserveAmount, &r.PerilCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectContainerWithinLimit3 approves project container after the broker amends the slip.
func IsProjectContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectContainerWithinAuthority2 re-rates project container for the monthly bordereau.
func IsProjectContainerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectContainerWithinLimit4 screens project container ahead of the audit cut-off.
func IsProjectContainerWithinLimit4(amount float64, ceiling float64) bool {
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

// FindProjectContainerByVoyageRef returns every project container matching the voyage ref.
func (s *Store) FindProjectContainerByVoyageRef(ctx context.Context, voyageRef string) ([]ProjectContainer, error) {
	const q = `SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date
		FROM qnm.project_container WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectContainerByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectContainer
	for rows.Next() {
		var r ProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Quantity, &r.ReserveAmount, &r.PerilCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectContainerByProjectRef returns every project container matching the project ref.
func (s *Store) FindProjectContainerByProjectRef(ctx context.Context, projectRef string) ([]ProjectContainer, error) {
	const q = `SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date
		FROM qnm.project_container WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectContainerByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectContainer
	for rows.Next() {
		var r ProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Quantity, &r.ReserveAmount, &r.PerilCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectContainerWithinAuthority3 extracts project container when the vessel changes flag.
func IsProjectContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectContainerWithinTolerance2 reverses project container for the monthly bordereau.
func IsProjectContainerWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsProjectContainerWithinAppetite3 validates project container when the surveyor report arrives.
func IsProjectContainerWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsProjectContainerWithinLimit5 loads project container before it reaches the ledger.
func IsProjectContainerWithinLimit5(amount float64, ceiling float64) bool {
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

