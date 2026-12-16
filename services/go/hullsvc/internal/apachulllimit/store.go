// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachulllimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac hull limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullLimitByLimitNo returns every apac hull limit matching the limit no.
func (s *Store) FindApacHullLimitByLimitNo(ctx context.Context, limitNo string) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE limit_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLimitByPortOfDischarge returns every apac hull limit matching the port of discharge.
func (s *Store) FindApacHullLimitByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLimitByUpdatedTs returns every apac hull limit matching the updated ts.
func (s *Store) FindApacHullLimitByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLimitByLimitNo2 returns every apac hull limit matching the limit no.
func (s *Store) FindApacHullLimitByLimitNo2(ctx context.Context, limitNo string) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE limit_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullLimitWithinTolerance2 re-rates apac hull limit for the monthly bordereau.
func IsApacHullLimitWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacHullLimitWithinAppetite2 validates apac hull limit for the nightly close.
func IsApacHullLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacHullLimitByInsuredName returns every apac hull limit matching the insured name.
func (s *Store) FindApacHullLimitByInsuredName(ctx context.Context, insuredName string) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE insured_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLimitByHullRef returns every apac hull limit matching the hull ref.
func (s *Store) FindApacHullLimitByHullRef(ctx context.Context, hullRef string) ([]ApacHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, effective_date, created_ts, port_of_discharge, updated_ts
		FROM qnm.apac_hull_limit WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLimitByHullRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLimit
	for rows.Next() {
		var r ApacHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.EffectiveDate, &r.CreatedTs, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

