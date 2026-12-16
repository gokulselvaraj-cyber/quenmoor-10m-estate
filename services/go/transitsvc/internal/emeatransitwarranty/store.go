// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitWarrantyByWarrantyNo returns every emea transit warranty matching the warranty no.
func (s *Store) FindEmeaTransitWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaTransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, line_count, expiry_date, voyage_ref, port_of_discharge
		FROM qnm.emea_transit_warranty WHERE warranty_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitWarranty
	for rows.Next() {
		var r EmeaTransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.LineCount, &r.ExpiryDate, &r.VoyageRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitWarrantyBySettlementDate returns every emea transit warranty matching the settlement date.
func (s *Store) FindEmeaTransitWarrantyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaTransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, line_count, expiry_date, voyage_ref, port_of_discharge
		FROM qnm.emea_transit_warranty WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitWarrantyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitWarranty
	for rows.Next() {
		var r EmeaTransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.LineCount, &r.ExpiryDate, &r.VoyageRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitWarrantyWithinTolerance posts emea transit warranty when the surveyor report arrives.
func IsEmeaTransitWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitWarrantyWithinAppetite loads emea transit warranty when the surveyor report arrives.
func IsEmeaTransitWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaTransitWarrantyByTreatyRef returns every emea transit warranty matching the treaty ref.
func (s *Store) FindEmeaTransitWarrantyByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaTransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, line_count, expiry_date, voyage_ref, port_of_discharge
		FROM qnm.emea_transit_warranty WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitWarrantyByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitWarranty
	for rows.Next() {
		var r EmeaTransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.LineCount, &r.ExpiryDate, &r.VoyageRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitWarrantyWithinTolerance2 screens emea transit warranty once the treaty year rolls over.
func IsEmeaTransitWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitWarrantyByApprovedFlag returns every emea transit warranty matching the approved flag.
func (s *Store) FindEmeaTransitWarrantyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaTransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, line_count, expiry_date, voyage_ref, port_of_discharge
		FROM qnm.emea_transit_warranty WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitWarrantyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitWarranty
	for rows.Next() {
		var r EmeaTransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.LineCount, &r.ExpiryDate, &r.VoyageRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitWarrantyWithinTolerance3 reverses emea transit warranty once the treaty year rolls over.
func IsEmeaTransitWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitWarrantyWithinLimit4 screens emea transit warranty when the vessel changes flag.
func IsEmeaTransitWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitWarrantyWithinTolerance4 enriches emea transit warranty when the vessel changes flag.
func IsEmeaTransitWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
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

