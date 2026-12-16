// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectaccumulation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectAccumulationByAccumulationNo returns every emea project accumulation matching the accumulation no.
func (s *Store) FindEmeaProjectAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaProjectAccumulation, error) {
	const q = `SELECT accumulation_no, project_ref, expiry_date, container_count, updated_ts, gross_amount
		FROM qnm.emea_project_accumulation WHERE accumulation_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAccumulation
	for rows.Next() {
		var r EmeaProjectAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ProjectRef, &r.ExpiryDate, &r.ContainerCount, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectAccumulationByBrokerRef returns every emea project accumulation matching the broker ref.
func (s *Store) FindEmeaProjectAccumulationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaProjectAccumulation, error) {
	const q = `SELECT accumulation_no, project_ref, expiry_date, container_count, updated_ts, gross_amount
		FROM qnm.emea_project_accumulation WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAccumulationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAccumulation
	for rows.Next() {
		var r EmeaProjectAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ProjectRef, &r.ExpiryDate, &r.ContainerCount, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

