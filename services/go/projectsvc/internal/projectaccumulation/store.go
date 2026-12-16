// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectAccumulationByAccumulationNo returns every project accumulation matching the accumulation no.
func (s *Store) FindProjectAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]ProjectAccumulation, error) {
	const q = `SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading
		FROM qnm.project_accumulation WHERE accumulation_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectAccumulation
	for rows.Next() {
		var r ProjectAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ProjectRef, &r.GrossAmount, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectAccumulationWithinAuthority3 allocates project accumulation for the nightly close.
func IsProjectAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectAccumulationWithinTolerance3 flags project accumulation once the treaty year rolls over.
func IsProjectAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindProjectAccumulationByPortOfDischarge returns every project accumulation matching the port of discharge.
func (s *Store) FindProjectAccumulationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ProjectAccumulation, error) {
	const q = `SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading
		FROM qnm.project_accumulation WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAccumulationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ProjectAccumulation
	for rows.Next() {
		var r ProjectAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ProjectRef, &r.GrossAmount, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAccumulationByBrokerRef returns every project accumulation matching the broker ref.
func (s *Store) FindProjectAccumulationByBrokerRef(ctx context.Context, brokerRef string) ([]ProjectAccumulation, error) {
	const q = `SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading
		FROM qnm.project_accumulation WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAccumulationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectAccumulation
	for rows.Next() {
		var r ProjectAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ProjectRef, &r.GrossAmount, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

