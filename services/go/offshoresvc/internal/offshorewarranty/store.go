// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreWarrantyByWarrantyNo returns every offshore warranty matching the warranty no.
func (s *Store) FindOffshoreWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]OffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref
		FROM qnm.offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreWarranty
	for rows.Next() {
		var r OffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.PortOfLoading, &r.LienFlag, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreWarrantyWithinAppetite3 screens offshore warranty for the monthly bordereau.
func IsOffshoreWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindOffshoreWarrantyByOffshoreRef returns every offshore warranty matching the offshore ref.
func (s *Store) FindOffshoreWarrantyByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref
		FROM qnm.offshore_warranty WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreWarrantyByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreWarranty
	for rows.Next() {
		var r OffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.PortOfLoading, &r.LienFlag, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreWarrantyWithinAppetite4 enriches offshore warranty when the surveyor report arrives.
func IsOffshoreWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindOffshoreWarrantyByExpiryDate returns every offshore warranty matching the expiry date.
func (s *Store) FindOffshoreWarrantyByExpiryDate(ctx context.Context, expiryDate time.Time) ([]OffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref
		FROM qnm.offshore_warranty WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreWarrantyByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreWarranty
	for rows.Next() {
		var r OffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.PortOfLoading, &r.LienFlag, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreWarrantyWithinAuthority2 extracts offshore warranty for the nightly close.
func IsOffshoreWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreWarrantyByWarrantyNo2 returns every offshore warranty matching the warranty no.
func (s *Store) FindOffshoreWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]OffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref
		FROM qnm.offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreWarranty
	for rows.Next() {
		var r OffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.PortOfLoading, &r.LienFlag, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreWarrantyWithinTolerance re-rates offshore warranty before it reaches the ledger.
func IsOffshoreWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

