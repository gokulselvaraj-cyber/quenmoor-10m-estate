// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoexclusion

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads cargo exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoExclusionByExclusionNo returns every cargo exclusion matching the exclusion no.
func (s *Store) FindCargoExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]CargoExclusion, error) {
	const q = `SELECT exclusion_no, cargo_ref, net_amount, created_ts, peril_code, container_count
		FROM qnm.cargo_exclusion WHERE exclusion_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoExclusion
	for rows.Next() {
		var r CargoExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.CargoRef, &r.NetAmount, &r.CreatedTs, &r.PerilCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoExclusionByCargoRef returns every cargo exclusion matching the cargo ref.
func (s *Store) FindCargoExclusionByCargoRef(ctx context.Context, cargoRef string) ([]CargoExclusion, error) {
	const q = `SELECT exclusion_no, cargo_ref, net_amount, created_ts, peril_code, container_count
		FROM qnm.cargo_exclusion WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExclusionByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoExclusion
	for rows.Next() {
		var r CargoExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.CargoRef, &r.NetAmount, &r.CreatedTs, &r.PerilCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

