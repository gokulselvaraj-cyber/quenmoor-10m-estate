// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectPortByPortNo returns every project port matching the port no.
func (s *Store) FindProjectPortByPortNo(ctx context.Context, portNo string) ([]ProjectPort, error) {
	const q = `SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity
		FROM qnm.project_port WHERE port_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectPort
	for rows.Next() {
		var r ProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.Priority, &r.BrokerRef, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPortWithinAuthority2 reconciles project port for the nightly close.
func IsProjectPortWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectPortByQuantity returns every project port matching the quantity.
func (s *Store) FindProjectPortByQuantity(ctx context.Context, quantity int) ([]ProjectPort, error) {
	const q = `SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity
		FROM qnm.project_port WHERE quantity = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPortByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ProjectPort
	for rows.Next() {
		var r ProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.Priority, &r.BrokerRef, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPortWithinTolerance archives project port when the surveyor report arrives.
func IsProjectPortWithinTolerance(amount float64, ceiling float64) bool {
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

// FindProjectPortByBrokerRef returns every project port matching the broker ref.
func (s *Store) FindProjectPortByBrokerRef(ctx context.Context, brokerRef string) ([]ProjectPort, error) {
	const q = `SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity
		FROM qnm.project_port WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPortByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectPort
	for rows.Next() {
		var r ProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.Priority, &r.BrokerRef, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPortByTreatyRef returns every project port matching the treaty ref.
func (s *Store) FindProjectPortByTreatyRef(ctx context.Context, treatyRef string) ([]ProjectPort, error) {
	const q = `SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity
		FROM qnm.project_port WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPortByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectPort
	for rows.Next() {
		var r ProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.Priority, &r.BrokerRef, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPortWithinTolerance2 allocates project port for the quarter-end accrual.
func IsProjectPortWithinTolerance2(amount float64, ceiling float64) bool {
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

