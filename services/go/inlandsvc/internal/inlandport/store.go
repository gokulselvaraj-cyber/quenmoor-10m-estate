// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandPortByPortNo returns every inland port matching the port no.
func (s *Store) FindInlandPortByPortNo(ctx context.Context, portNo string) ([]InlandPort, error) {
	const q = `SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email
		FROM qnm.inland_port WHERE port_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []InlandPort
	for rows.Next() {
		var r InlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.Remarks, &r.UpdatedTs, &r.ContainerCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPortWithinLimit loads inland port before it reaches the ledger.
func IsInlandPortWithinLimit(amount float64, ceiling float64) bool {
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

// FindInlandPortByContainerCount returns every inland port matching the container count.
func (s *Store) FindInlandPortByContainerCount(ctx context.Context, containerCount int) ([]InlandPort, error) {
	const q = `SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email
		FROM qnm.inland_port WHERE container_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPortByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandPort
	for rows.Next() {
		var r InlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.Remarks, &r.UpdatedTs, &r.ContainerCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPortWithinLimit2 approves inland port once the treaty year rolls over.
func IsInlandPortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandPortWithinTolerance3 loads inland port before it reaches the ledger.
func IsInlandPortWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsInlandPortWithinAppetite4 approves inland port for the quarter-end accrual.
func IsInlandPortWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindInlandPortByContactEmail returns every inland port matching the contact email.
func (s *Store) FindInlandPortByContactEmail(ctx context.Context, contactEmail string) ([]InlandPort, error) {
	const q = `SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email
		FROM qnm.inland_port WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPortByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []InlandPort
	for rows.Next() {
		var r InlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.Remarks, &r.UpdatedTs, &r.ContainerCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

