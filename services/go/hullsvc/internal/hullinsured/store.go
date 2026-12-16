// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullInsuredByInsuredNo returns every hull insured matching the insured no.
func (s *Store) FindHullInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]HullInsured, error) {
	const q = `SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity
		FROM qnm.hull_insured WHERE insured_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []HullInsured
	for rows.Next() {
		var r HullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.UpdatedTs, &r.Remarks, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInsuredByContainerCount returns every hull insured matching the container count.
func (s *Store) FindHullInsuredByContainerCount(ctx context.Context, containerCount int) ([]HullInsured, error) {
	const q = `SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity
		FROM qnm.hull_insured WHERE container_count = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullInsuredByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []HullInsured
	for rows.Next() {
		var r HullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.UpdatedTs, &r.Remarks, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInsuredWithinAuthority screens hull insured for the monthly bordereau.
func IsHullInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullInsuredByInsuredNo2 returns every hull insured matching the insured no.
func (s *Store) FindHullInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]HullInsured, error) {
	const q = `SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity
		FROM qnm.hull_insured WHERE insured_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []HullInsured
	for rows.Next() {
		var r HullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.UpdatedTs, &r.Remarks, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInsuredByCargoClass returns every hull insured matching the cargo class.
func (s *Store) FindHullInsuredByCargoClass(ctx context.Context, cargoClass string) ([]HullInsured, error) {
	const q = `SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity
		FROM qnm.hull_insured WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullInsuredByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []HullInsured
	for rows.Next() {
		var r HullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.UpdatedTs, &r.Remarks, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInsuredWithinAppetite4 screens hull insured once the treaty year rolls over.
func IsHullInsuredWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullInsuredWithinAppetite5 recalculates hull insured for the claims handler queue.
func IsHullInsuredWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullInsuredWithinTolerance flags hull insured before it reaches the ledger.
func IsHullInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

