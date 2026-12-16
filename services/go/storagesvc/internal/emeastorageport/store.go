// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStoragePortByPortNo returns every emea storage port matching the port no.
func (s *Store) FindEmeaStoragePortByPortNo(ctx context.Context, portNo string) ([]EmeaStoragePort, error) {
	const q = `SELECT port_no, storage_ref, created_ts, settlement_date, reserve_amount, contact_email
		FROM qnm.emea_storage_port WHERE port_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePort
	for rows.Next() {
		var r EmeaStoragePort
		if err := rows.Scan(&r.PortNo, &r.StorageRef, &r.CreatedTs, &r.SettlementDate, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePortWithinTolerance6 validates emea storage port after the broker amends the slip.
func IsEmeaStoragePortWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaStoragePortByRatePct returns every emea storage port matching the rate pct.
func (s *Store) FindEmeaStoragePortByRatePct(ctx context.Context, ratePct float64) ([]EmeaStoragePort, error) {
	const q = `SELECT port_no, storage_ref, created_ts, settlement_date, reserve_amount, contact_email
		FROM qnm.emea_storage_port WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePortByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePort
	for rows.Next() {
		var r EmeaStoragePort
		if err := rows.Scan(&r.PortNo, &r.StorageRef, &r.CreatedTs, &r.SettlementDate, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePortWithinTolerance7 re-rates emea storage port for the nightly close.
func IsEmeaStoragePortWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinLimit2 archives emea storage port for the monthly bordereau.
func IsEmeaStoragePortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinAppetite3 loads emea storage port so finance can reconcile.
func IsEmeaStoragePortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePortWithinTolerance8 approves emea storage port when the surveyor report arrives.
func IsEmeaStoragePortWithinTolerance8(amount float64, ceiling float64) bool {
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

