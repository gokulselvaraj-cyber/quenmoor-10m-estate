// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetPerilByPerilNo returns every emea fleet peril matching the peril no.
func (s *Store) FindEmeaFleetPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaFleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, effective_date, reserve_amount, gross_amount, treaty_ref
		FROM qnm.emea_fleet_peril WHERE peril_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPeril
	for rows.Next() {
		var r EmeaFleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.EffectiveDate, &r.ReserveAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPerilByEffectiveDate returns every emea fleet peril matching the effective date.
func (s *Store) FindEmeaFleetPerilByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, effective_date, reserve_amount, gross_amount, treaty_ref
		FROM qnm.emea_fleet_peril WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPerilByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPeril
	for rows.Next() {
		var r EmeaFleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.EffectiveDate, &r.ReserveAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPerilWithinTolerance2 reconciles emea fleet peril so finance can reconcile.
func IsEmeaFleetPerilWithinTolerance2(amount float64, ceiling float64) bool {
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

