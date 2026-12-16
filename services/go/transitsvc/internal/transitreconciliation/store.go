// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitReconciliationByReconciliationNo returns every transit reconciliation matching the reconciliation no.
func (s *Store) FindTransitReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]TransitReconciliation, error) {
	const q = `SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class
		FROM qnm.transit_reconciliation WHERE reconciliation_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []TransitReconciliation
	for rows.Next() {
		var r TransitReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.TransitRef, &r.ContactEmail, &r.VoyageRef, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitReconciliationWithinLimit3 approves transit reconciliation for sanction screening.
func IsTransitReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitReconciliationWithinAppetite2 approves transit reconciliation once the treaty year rolls over.
func IsTransitReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitReconciliationByCargoClass returns every transit reconciliation matching the cargo class.
func (s *Store) FindTransitReconciliationByCargoClass(ctx context.Context, cargoClass string) ([]TransitReconciliation, error) {
	const q = `SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class
		FROM qnm.transit_reconciliation WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReconciliationByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []TransitReconciliation
	for rows.Next() {
		var r TransitReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.TransitRef, &r.ContactEmail, &r.VoyageRef, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

