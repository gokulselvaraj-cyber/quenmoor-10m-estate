// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarinePortByPortNo returns every marine port matching the port no.
func (s *Store) FindMarinePortByPortNo(ctx context.Context, portNo string) ([]MarinePort, error) {
	const q = `SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name
		FROM qnm.marine_port WHERE port_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []MarinePort
	for rows.Next() {
		var r MarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.TreatyRef, &r.Priority, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarinePortWithinLimit reports on marine port for sanction screening.
func IsMarinePortWithinLimit(amount float64, ceiling float64) bool {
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

// FindMarinePortByTreatyRef returns every marine port matching the treaty ref.
func (s *Store) FindMarinePortByTreatyRef(ctx context.Context, treatyRef string) ([]MarinePort, error) {
	const q = `SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name
		FROM qnm.marine_port WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePortByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []MarinePort
	for rows.Next() {
		var r MarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.TreatyRef, &r.Priority, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarinePortWithinAppetite4 posts marine port when the surveyor report arrives.
func IsMarinePortWithinAppetite4(amount float64, ceiling float64) bool {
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

