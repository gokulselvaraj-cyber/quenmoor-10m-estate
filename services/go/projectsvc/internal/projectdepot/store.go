// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectDepotByDepotNo returns every project depot matching the depot no.
func (s *Store) FindProjectDepotByDepotNo(ctx context.Context, depotNo string) ([]ProjectDepot, error) {
	const q = `SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code
		FROM qnm.project_depot WHERE depot_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectDepot
	for rows.Next() {
		var r ProjectDepot
		if err := rows.Scan(&r.DepotNo, &r.ProjectRef, &r.ApprovedFlag, &r.NetAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectDepotWithinAuthority2 screens project depot so finance can reconcile.
func IsProjectDepotWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindProjectDepotByGrossAmount returns every project depot matching the gross amount.
func (s *Store) FindProjectDepotByGrossAmount(ctx context.Context, grossAmount float64) ([]ProjectDepot, error) {
	const q = `SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code
		FROM qnm.project_depot WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDepotByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectDepot
	for rows.Next() {
		var r ProjectDepot
		if err := rows.Scan(&r.DepotNo, &r.ProjectRef, &r.ApprovedFlag, &r.NetAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDepotByUpdatedTs returns every project depot matching the updated ts.
func (s *Store) FindProjectDepotByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ProjectDepot, error) {
	const q = `SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code
		FROM qnm.project_depot WHERE updated_ts = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDepotByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectDepot
	for rows.Next() {
		var r ProjectDepot
		if err := rows.Scan(&r.DepotNo, &r.ProjectRef, &r.ApprovedFlag, &r.NetAmount, &r.ReserveAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectDepotWithinTolerance2 allocates project depot for the nightly close.
func IsProjectDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

