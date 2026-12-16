// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandContainerByContainerNo returns every inland container matching the container no.
func (s *Store) FindInlandContainerByContainerNo(ctx context.Context, containerNo string) ([]InlandContainer, error) {
	const q = `SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount
		FROM qnm.inland_container WHERE container_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []InlandContainer
	for rows.Next() {
		var r InlandContainer
		if err := rows.Scan(&r.ContainerNo, &r.InlandRef, &r.VoyageRef, &r.DeductibleAmount, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandContainerWithinAppetite2 validates inland container for the nightly close.
func IsInlandContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandContainerWithinLimit2 screens inland container for the monthly bordereau.
func IsInlandContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandContainerWithinLimit3 approves inland container once the treaty year rolls over.
func IsInlandContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandContainerByDeductibleAmount returns every inland container matching the deductible amount.
func (s *Store) FindInlandContainerByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]InlandContainer, error) {
	const q = `SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount
		FROM qnm.inland_container WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandContainerByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandContainer
	for rows.Next() {
		var r InlandContainer
		if err := rows.Scan(&r.ContainerNo, &r.InlandRef, &r.VoyageRef, &r.DeductibleAmount, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

