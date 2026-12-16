// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetAccumulationByAccumulationNo returns every apac fleet accumulation matching the accumulation no.
func (s *Store) FindApacFleetAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]ApacFleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, effective_date, contact_email, peril_code, broker_ref
		FROM qnm.apac_fleet_accumulation WHERE accumulation_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAccumulation
	for rows.Next() {
		var r ApacFleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.EffectiveDate, &r.ContactEmail, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetAccumulationByPerilCode returns every apac fleet accumulation matching the peril code.
func (s *Store) FindApacFleetAccumulationByPerilCode(ctx context.Context, perilCode string) ([]ApacFleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, effective_date, contact_email, peril_code, broker_ref
		FROM qnm.apac_fleet_accumulation WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAccumulationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAccumulation
	for rows.Next() {
		var r ApacFleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.EffectiveDate, &r.ContactEmail, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetAccumulationByAccumulationNo2 returns every apac fleet accumulation matching the accumulation no.
func (s *Store) FindApacFleetAccumulationByAccumulationNo2(ctx context.Context, accumulationNo string) ([]ApacFleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, effective_date, contact_email, peril_code, broker_ref
		FROM qnm.apac_fleet_accumulation WHERE accumulation_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAccumulationByAccumulationNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAccumulation
	for rows.Next() {
		var r ApacFleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.EffectiveDate, &r.ContactEmail, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetAccumulationByVesselName returns every apac fleet accumulation matching the vessel name.
func (s *Store) FindApacFleetAccumulationByVesselName(ctx context.Context, vesselName string) ([]ApacFleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, effective_date, contact_email, peril_code, broker_ref
		FROM qnm.apac_fleet_accumulation WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAccumulationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAccumulation
	for rows.Next() {
		var r ApacFleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.EffectiveDate, &r.ContactEmail, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetAccumulationWithinAppetite allocates apac fleet accumulation when the surveyor report arrives.
func IsApacFleetAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetAccumulationWithinAuthority3 recalculates apac fleet accumulation before it reaches the ledger.
func IsApacFleetAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacFleetAccumulationWithinAppetite2 posts apac fleet accumulation for the quarter-end accrual.
func IsApacFleetAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

