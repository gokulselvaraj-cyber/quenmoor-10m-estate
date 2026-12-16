// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCommissionByCommissionNo returns every cargo commission matching the commission no.
func (s *Store) FindCargoCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE commission_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCommissionWithinLimit4 enriches cargo commission for sanction screening.
func IsCargoCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindCargoCommissionByCargoRef returns every cargo commission matching the cargo ref.
func (s *Store) FindCargoCommissionByCargoRef(ctx context.Context, cargoRef string) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCommissionWithinAuthority approves cargo commission so finance can reconcile.
func IsCargoCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// FindCargoCommissionByCommissionNo2 returns every cargo commission matching the commission no.
func (s *Store) FindCargoCommissionByCommissionNo2(ctx context.Context, commissionNo string) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE commission_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByCommissionNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCommissionByExpiryDate returns every cargo commission matching the expiry date.
func (s *Store) FindCargoCommissionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCommissionByContainerCount returns every cargo commission matching the container count.
func (s *Store) FindCargoCommissionByContainerCount(ctx context.Context, containerCount int) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCommissionWithinAppetite4 recalculates cargo commission before it reaches the ledger.
func IsCargoCommissionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindCargoCommissionByRatePct returns every cargo commission matching the rate pct.
func (s *Store) FindCargoCommissionByRatePct(ctx context.Context, ratePct float64) ([]CargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code
		FROM qnm.cargo_commission WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCommissionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoCommission
	for rows.Next() {
		var r CargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.InsuredName, &r.ExpiryDate, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

