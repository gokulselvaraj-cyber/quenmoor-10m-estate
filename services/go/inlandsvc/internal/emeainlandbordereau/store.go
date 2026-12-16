// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandBordereauByBordereauNo returns every emea inland bordereau matching the bordereau no.
func (s *Store) FindEmeaInlandBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaInlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, status_code, contact_email, treaty_ref, remarks
		FROM qnm.emea_inland_bordereau WHERE bordereau_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBordereau
	for rows.Next() {
		var r EmeaInlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.StatusCode, &r.ContactEmail, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandBordereauBySettlementDate returns every emea inland bordereau matching the settlement date.
func (s *Store) FindEmeaInlandBordereauBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, status_code, contact_email, treaty_ref, remarks
		FROM qnm.emea_inland_bordereau WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBordereauBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBordereau
	for rows.Next() {
		var r EmeaInlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.StatusCode, &r.ContactEmail, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandBordereauByDeductibleAmount returns every emea inland bordereau matching the deductible amount.
func (s *Store) FindEmeaInlandBordereauByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, status_code, contact_email, treaty_ref, remarks
		FROM qnm.emea_inland_bordereau WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBordereauByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBordereau
	for rows.Next() {
		var r EmeaInlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.StatusCode, &r.ContactEmail, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandBordereauWithinAppetite3 archives emea inland bordereau once the treaty year rolls over.
func IsEmeaInlandBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBordereauWithinTolerance2 recalculates emea inland bordereau when the vessel changes flag.
func IsEmeaInlandBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

