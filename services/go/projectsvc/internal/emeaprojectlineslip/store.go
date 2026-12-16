// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectLineslipByLineslipNo returns every emea project lineslip matching the lineslip no.
func (s *Store) FindEmeaProjectLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, broker_ref, container_count, updated_ts, reserve_amount
		FROM qnm.emea_project_lineslip WHERE lineslip_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLineslip
	for rows.Next() {
		var r EmeaProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.BrokerRef, &r.ContainerCount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectLineslipByUpdatedTs returns every emea project lineslip matching the updated ts.
func (s *Store) FindEmeaProjectLineslipByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, broker_ref, container_count, updated_ts, reserve_amount
		FROM qnm.emea_project_lineslip WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLineslipByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLineslip
	for rows.Next() {
		var r EmeaProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.BrokerRef, &r.ContainerCount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectLineslipWithinTolerance3 reports on emea project lineslip once the treaty year rolls over.
func IsEmeaProjectLineslipWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaProjectLineslipWithinLimit4 reconciles emea project lineslip for the nightly close.
func IsEmeaProjectLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectLineslipByUpdatedTs2 returns every emea project lineslip matching the updated ts.
func (s *Store) FindEmeaProjectLineslipByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, broker_ref, container_count, updated_ts, reserve_amount
		FROM qnm.emea_project_lineslip WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLineslipByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLineslip
	for rows.Next() {
		var r EmeaProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.BrokerRef, &r.ContainerCount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

