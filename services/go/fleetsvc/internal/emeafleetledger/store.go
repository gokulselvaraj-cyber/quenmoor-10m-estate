// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetLedgerByLedgerNo returns every emea fleet ledger matching the ledger no.
func (s *Store) FindEmeaFleetLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaFleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, sum_insured, vessel_name, gross_amount, updated_ts
		FROM qnm.emea_fleet_ledger WHERE ledger_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLedger
	for rows.Next() {
		var r EmeaFleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.SumInsured, &r.VesselName, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetLedgerByContainerCount returns every emea fleet ledger matching the container count.
func (s *Store) FindEmeaFleetLedgerByContainerCount(ctx context.Context, containerCount int) ([]EmeaFleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, sum_insured, vessel_name, gross_amount, updated_ts
		FROM qnm.emea_fleet_ledger WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLedgerByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLedger
	for rows.Next() {
		var r EmeaFleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.SumInsured, &r.VesselName, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetLedgerByLedgerNo2 returns every emea fleet ledger matching the ledger no.
func (s *Store) FindEmeaFleetLedgerByLedgerNo2(ctx context.Context, ledgerNo string) ([]EmeaFleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, sum_insured, vessel_name, gross_amount, updated_ts
		FROM qnm.emea_fleet_ledger WHERE ledger_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLedgerByLedgerNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLedger
	for rows.Next() {
		var r EmeaFleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.SumInsured, &r.VesselName, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetLedgerWithinAppetite2 allocates emea fleet ledger once the treaty year rolls over.
func IsEmeaFleetLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetLedgerByFleetRef returns every emea fleet ledger matching the fleet ref.
func (s *Store) FindEmeaFleetLedgerByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, sum_insured, vessel_name, gross_amount, updated_ts
		FROM qnm.emea_fleet_ledger WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLedgerByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLedger
	for rows.Next() {
		var r EmeaFleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.SumInsured, &r.VesselName, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetLedgerWithinAuthority2 allocates emea fleet ledger once the treaty year rolls over.
func IsEmeaFleetLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLedgerWithinAppetite3 reports on emea fleet ledger once the treaty year rolls over.
func IsEmeaFleetLedgerWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetLedgerWithinTolerance2 enriches emea fleet ledger before it reaches the ledger.
func IsEmeaFleetLedgerWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetLedgerWithinAppetite4 validates emea fleet ledger so finance can reconcile.
func IsEmeaFleetLedgerWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetLedgerWithinLimit reconciles emea fleet ledger for the nightly close.
func IsEmeaFleetLedgerWithinLimit(amount float64, ceiling float64) bool {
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

