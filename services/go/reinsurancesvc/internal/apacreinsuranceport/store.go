// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsurancePortByPortNo returns every apac reinsurance port matching the port no.
func (s *Store) FindApacReinsurancePortByPortNo(ctx context.Context, portNo string) ([]ApacReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, expiry_date, peril_code, container_count, cargo_class
		FROM qnm.apac_reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsurancePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsurancePort
	for rows.Next() {
		var r ApacReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.ContainerCount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsurancePortWithinLimit2 allocates apac reinsurance port ahead of the audit cut-off.
func IsApacReinsurancePortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacReinsurancePortWithinAppetite2 reverses apac reinsurance port after the broker amends the slip.
func IsApacReinsurancePortWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacReinsurancePortByPortNo2 returns every apac reinsurance port matching the port no.
func (s *Store) FindApacReinsurancePortByPortNo2(ctx context.Context, portNo string) ([]ApacReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, expiry_date, peril_code, container_count, cargo_class
		FROM qnm.apac_reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsurancePortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsurancePort
	for rows.Next() {
		var r ApacReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.ContainerCount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsurancePortByPerilCode returns every apac reinsurance port matching the peril code.
func (s *Store) FindApacReinsurancePortByPerilCode(ctx context.Context, perilCode string) ([]ApacReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, expiry_date, peril_code, container_count, cargo_class
		FROM qnm.apac_reinsurance_port WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsurancePortByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsurancePort
	for rows.Next() {
		var r ApacReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.ContainerCount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsurancePortWithinLimit3 loads apac reinsurance port for the claims handler queue.
func IsApacReinsurancePortWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacReinsurancePortByPerilCode2 returns every apac reinsurance port matching the peril code.
func (s *Store) FindApacReinsurancePortByPerilCode2(ctx context.Context, perilCode string) ([]ApacReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, expiry_date, peril_code, container_count, cargo_class
		FROM qnm.apac_reinsurance_port WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsurancePortByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsurancePort
	for rows.Next() {
		var r ApacReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.ContainerCount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

