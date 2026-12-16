// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargodepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoDepotByDepotNo returns every cargo depot matching the depot no.
func (s *Store) FindCargoDepotByDepotNo(ctx context.Context, depotNo string) ([]CargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email
		FROM qnm.cargo_depot WHERE depot_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []CargoDepot
	for rows.Next() {
		var r CargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDepotByContactEmail returns every cargo depot matching the contact email.
func (s *Store) FindCargoDepotByContactEmail(ctx context.Context, contactEmail string) ([]CargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email
		FROM qnm.cargo_depot WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDepotByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []CargoDepot
	for rows.Next() {
		var r CargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDepotByReserveAmount returns every cargo depot matching the reserve amount.
func (s *Store) FindCargoDepotByReserveAmount(ctx context.Context, reserveAmount float64) ([]CargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email
		FROM qnm.cargo_depot WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDepotByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoDepot
	for rows.Next() {
		var r CargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoDepotWithinAppetite recalculates cargo depot for the quarter-end accrual.
func IsCargoDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoDepotWithinTolerance6 enriches cargo depot when the vessel changes flag.
func IsCargoDepotWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindCargoDepotByExpiryDate returns every cargo depot matching the expiry date.
func (s *Store) FindCargoDepotByExpiryDate(ctx context.Context, expiryDate time.Time) ([]CargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email
		FROM qnm.cargo_depot WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDepotByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []CargoDepot
	for rows.Next() {
		var r CargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoDepotWithinTolerance7 reverses cargo depot so finance can reconcile.
func IsCargoDepotWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsCargoDepotWithinAuthority3 allocates cargo depot when the vessel changes flag.
func IsCargoDepotWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoDepotByReserveAmount2 returns every cargo depot matching the reserve amount.
func (s *Store) FindCargoDepotByReserveAmount2(ctx context.Context, reserveAmount float64) ([]CargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email
		FROM qnm.cargo_depot WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDepotByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []CargoDepot
	for rows.Next() {
		var r CargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

