// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetBinderByBinderNo returns every emea fleet binder matching the binder no.
func (s *Store) FindEmeaFleetBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaFleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, broker_ref, cancelled_flag, reserve_amount, updated_ts
		FROM qnm.emea_fleet_binder WHERE binder_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBinder
	for rows.Next() {
		var r EmeaFleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.BrokerRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetBinderWithinTolerance2 extracts emea fleet binder ahead of the audit cut-off.
func IsEmeaFleetBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetBinderByStatusCode returns every emea fleet binder matching the status code.
func (s *Store) FindEmeaFleetBinderByStatusCode(ctx context.Context, statusCode string) ([]EmeaFleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, broker_ref, cancelled_flag, reserve_amount, updated_ts
		FROM qnm.emea_fleet_binder WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBinderByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBinder
	for rows.Next() {
		var r EmeaFleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.BrokerRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

