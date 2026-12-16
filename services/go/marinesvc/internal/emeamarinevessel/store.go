// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineVesselByVesselNo returns every emea marine vessel matching the vessel no.
func (s *Store) FindEmeaMarineVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, container_count, sum_insured, reserve_amount, cargo_class
		FROM qnm.emea_marine_vessel WHERE vessel_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVessel
	for rows.Next() {
		var r EmeaMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.ContainerCount, &r.SumInsured, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineVesselWithinAuthority3 re-rates emea marine vessel before it reaches the ledger.
func IsEmeaMarineVesselWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineVesselByExpiryDate returns every emea marine vessel matching the expiry date.
func (s *Store) FindEmeaMarineVesselByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, container_count, sum_insured, reserve_amount, cargo_class
		FROM qnm.emea_marine_vessel WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVesselByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVessel
	for rows.Next() {
		var r EmeaMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.ContainerCount, &r.SumInsured, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineVesselByCancelledFlag returns every emea marine vessel matching the cancelled flag.
func (s *Store) FindEmeaMarineVesselByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, container_count, sum_insured, reserve_amount, cargo_class
		FROM qnm.emea_marine_vessel WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVesselByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVessel
	for rows.Next() {
		var r EmeaMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.ContainerCount, &r.SumInsured, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineVesselByCreatedBy returns every emea marine vessel matching the created by.
func (s *Store) FindEmeaMarineVesselByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, container_count, sum_insured, reserve_amount, cargo_class
		FROM qnm.emea_marine_vessel WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineVesselByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineVessel
	for rows.Next() {
		var r EmeaMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.ContainerCount, &r.SumInsured, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineVesselWithinAuthority4 enriches emea marine vessel once the treaty year rolls over.
func IsEmeaMarineVesselWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineVesselWithinAuthority5 archives emea marine vessel for the nightly close.
func IsEmeaMarineVesselWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineVesselWithinAuthority6 validates emea marine vessel for the quarter-end accrual.
func IsEmeaMarineVesselWithinAuthority6(amount float64, ceiling float64) bool {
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

