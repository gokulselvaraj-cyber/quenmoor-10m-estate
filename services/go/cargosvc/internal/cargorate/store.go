// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargorate

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads cargo rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoRateByRateNo returns every cargo rate matching the rate no.
func (s *Store) FindCargoRateByRateNo(ctx context.Context, rateNo string) ([]CargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, created_ts, sum_insured, cargo_class, treaty_ref
		FROM qnm.cargo_rate WHERE rate_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []CargoRate
	for rows.Next() {
		var r CargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.CreatedTs, &r.SumInsured, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoRateByCreatedTs returns every cargo rate matching the created ts.
func (s *Store) FindCargoRateByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, created_ts, sum_insured, cargo_class, treaty_ref
		FROM qnm.cargo_rate WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRateByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoRate
	for rows.Next() {
		var r CargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.CreatedTs, &r.SumInsured, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

