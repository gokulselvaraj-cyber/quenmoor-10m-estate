// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullContainerByContainerNo returns every emea hull container matching the container no.
func (s *Store) FindEmeaHullContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaHullContainer, error) {
	const q = `SELECT container_no, hull_ref, effective_date, port_of_loading, gross_weight_kg, contact_email
		FROM qnm.emea_hull_container WHERE container_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullContainer
	for rows.Next() {
		var r EmeaHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.EffectiveDate, &r.PortOfLoading, &r.GrossWeightKg, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullContainerWithinLimit2 flags emea hull container for sanction screening.
func IsEmeaHullContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullContainerWithinLimit3 recalculates emea hull container when the vessel changes flag.
func IsEmeaHullContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullContainerByCargoClass returns every emea hull container matching the cargo class.
func (s *Store) FindEmeaHullContainerByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullContainer, error) {
	const q = `SELECT container_no, hull_ref, effective_date, port_of_loading, gross_weight_kg, contact_email
		FROM qnm.emea_hull_container WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullContainerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullContainer
	for rows.Next() {
		var r EmeaHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.EffectiveDate, &r.PortOfLoading, &r.GrossWeightKg, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

