// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocontainer

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads cargo container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoContainerByContainerNo returns every cargo container matching the container no.
func (s *Store) FindCargoContainerByContainerNo(ctx context.Context, containerNo string) ([]CargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount
		FROM qnm.cargo_container WHERE container_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []CargoContainer
	for rows.Next() {
		var r CargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.LineCount, &r.CreatedTs, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoContainerByLineCount returns every cargo container matching the line count.
func (s *Store) FindCargoContainerByLineCount(ctx context.Context, lineCount int) ([]CargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount
		FROM qnm.cargo_container WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoContainerByLineCount: %w", err)
	}
	defer rows.Close()
	var out []CargoContainer
	for rows.Next() {
		var r CargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.LineCount, &r.CreatedTs, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoContainerByCargoRef returns every cargo container matching the cargo ref.
func (s *Store) FindCargoContainerByCargoRef(ctx context.Context, cargoRef string) ([]CargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount
		FROM qnm.cargo_container WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoContainerByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoContainer
	for rows.Next() {
		var r CargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.LineCount, &r.CreatedTs, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

