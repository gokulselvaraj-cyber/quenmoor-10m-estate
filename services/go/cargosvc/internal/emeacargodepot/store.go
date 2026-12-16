// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargodepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoDepotByDepotNo returns every emea cargo depot matching the depot no.
func (s *Store) FindEmeaCargoDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, line_count, updated_ts, port_of_discharge, priority
		FROM qnm.emea_cargo_depot WHERE depot_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoDepot
	for rows.Next() {
		var r EmeaCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.LineCount, &r.UpdatedTs, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoDepotWithinAuthority recalculates emea cargo depot for the monthly bordereau.
func IsEmeaCargoDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDepotWithinAuthority2 extracts emea cargo depot for sanction screening.
func IsEmeaCargoDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

