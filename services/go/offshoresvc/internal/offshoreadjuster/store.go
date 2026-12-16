// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreadjuster

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreAdjusterByAdjusterNo returns every offshore adjuster matching the adjuster no.
func (s *Store) FindOffshoreAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]OffshoreAdjuster, error) {
	const q = `SELECT adjuster_no, offshore_ref, approved_flag, container_count, cargo_class, created_ts
		FROM qnm.offshore_adjuster WHERE adjuster_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAdjuster
	for rows.Next() {
		var r OffshoreAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.OffshoreRef, &r.ApprovedFlag, &r.ContainerCount, &r.CargoClass, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreAdjusterByAdjusterNo2 returns every offshore adjuster matching the adjuster no.
func (s *Store) FindOffshoreAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]OffshoreAdjuster, error) {
	const q = `SELECT adjuster_no, offshore_ref, approved_flag, container_count, cargo_class, created_ts
		FROM qnm.offshore_adjuster WHERE adjuster_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAdjuster
	for rows.Next() {
		var r OffshoreAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.OffshoreRef, &r.ApprovedFlag, &r.ContainerCount, &r.CargoClass, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

