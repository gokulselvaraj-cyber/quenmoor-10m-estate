// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandbinder

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads inland binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandBinderByBinderNo returns every inland binder matching the binder no.
func (s *Store) FindInlandBinderByBinderNo(ctx context.Context, binderNo string) ([]InlandBinder, error) {
	const q = `SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag
		FROM qnm.inland_binder WHERE binder_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []InlandBinder
	for rows.Next() {
		var r InlandBinder
		if err := rows.Scan(&r.BinderNo, &r.InlandRef, &r.VesselName, &r.Priority, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandBinderByVesselName returns every inland binder matching the vessel name.
func (s *Store) FindInlandBinderByVesselName(ctx context.Context, vesselName string) ([]InlandBinder, error) {
	const q = `SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag
		FROM qnm.inland_binder WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBinderByVesselName: %w", err)
	}
	defer rows.Close()
	var out []InlandBinder
	for rows.Next() {
		var r InlandBinder
		if err := rows.Scan(&r.BinderNo, &r.InlandRef, &r.VesselName, &r.Priority, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

