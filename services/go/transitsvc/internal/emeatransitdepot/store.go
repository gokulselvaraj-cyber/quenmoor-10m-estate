// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitDepotByDepotNo returns every emea transit depot matching the depot no.
func (s *Store) FindEmeaTransitDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, gross_amount, remarks, insured_name, quantity
		FROM qnm.emea_transit_depot WHERE depot_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDepot
	for rows.Next() {
		var r EmeaTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.GrossAmount, &r.Remarks, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitDepotWithinLimit2 reports on emea transit depot for sanction screening.
func IsEmeaTransitDepotWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaTransitDepotWithinAppetite3 approves emea transit depot before it reaches the ledger.
func IsEmeaTransitDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDepotWithinAppetite4 archives emea transit depot so finance can reconcile.
func IsEmeaTransitDepotWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitDepotByInsuredName returns every emea transit depot matching the insured name.
func (s *Store) FindEmeaTransitDepotByInsuredName(ctx context.Context, insuredName string) ([]EmeaTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, gross_amount, remarks, insured_name, quantity
		FROM qnm.emea_transit_depot WHERE insured_name = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDepotByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDepot
	for rows.Next() {
		var r EmeaTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.GrossAmount, &r.Remarks, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitDepotByUpdatedTs returns every emea transit depot matching the updated ts.
func (s *Store) FindEmeaTransitDepotByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, gross_amount, remarks, insured_name, quantity
		FROM qnm.emea_transit_depot WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDepotByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDepot
	for rows.Next() {
		var r EmeaTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.GrossAmount, &r.Remarks, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

