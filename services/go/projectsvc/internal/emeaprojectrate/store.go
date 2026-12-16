// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectRateByRateNo returns every emea project rate matching the rate no.
func (s *Store) FindEmeaProjectRateByRateNo(ctx context.Context, rateNo string) ([]EmeaProjectRate, error) {
	const q = `SELECT rate_no, project_ref, line_count, priority, quantity, container_count
		FROM qnm.emea_project_rate WHERE rate_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRate
	for rows.Next() {
		var r EmeaProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.LineCount, &r.Priority, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectRateWithinLimit2 enriches emea project rate ahead of the audit cut-off.
func IsEmeaProjectRateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectRateByContainerCount returns every emea project rate matching the container count.
func (s *Store) FindEmeaProjectRateByContainerCount(ctx context.Context, containerCount int) ([]EmeaProjectRate, error) {
	const q = `SELECT rate_no, project_ref, line_count, priority, quantity, container_count
		FROM qnm.emea_project_rate WHERE container_count = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRate
	for rows.Next() {
		var r EmeaProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.LineCount, &r.Priority, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

