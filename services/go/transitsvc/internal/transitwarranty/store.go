// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitWarrantyByWarrantyNo returns every transit warranty matching the warranty no.
func (s *Store) FindTransitWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]TransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured
		FROM qnm.transit_warranty WHERE warranty_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []TransitWarranty
	for rows.Next() {
		var r TransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.TaxAmount, &r.Quantity, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitWarrantyWithinAuthority3 approves transit warranty for sanction screening.
func IsTransitWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitWarrantyByStatusCode returns every transit warranty matching the status code.
func (s *Store) FindTransitWarrantyByStatusCode(ctx context.Context, statusCode string) ([]TransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured
		FROM qnm.transit_warranty WHERE status_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitWarrantyByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []TransitWarranty
	for rows.Next() {
		var r TransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.TaxAmount, &r.Quantity, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitWarrantyByBrokerRef returns every transit warranty matching the broker ref.
func (s *Store) FindTransitWarrantyByBrokerRef(ctx context.Context, brokerRef string) ([]TransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured
		FROM qnm.transit_warranty WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitWarrantyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []TransitWarranty
	for rows.Next() {
		var r TransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.TaxAmount, &r.Quantity, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitWarrantyByPortOfDischarge returns every transit warranty matching the port of discharge.
func (s *Store) FindTransitWarrantyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]TransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured
		FROM qnm.transit_warranty WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindTransitWarrantyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []TransitWarranty
	for rows.Next() {
		var r TransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.TaxAmount, &r.Quantity, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitWarrantyByGrossAmount returns every transit warranty matching the gross amount.
func (s *Store) FindTransitWarrantyByGrossAmount(ctx context.Context, grossAmount float64) ([]TransitWarranty, error) {
	const q = `SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured
		FROM qnm.transit_warranty WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitWarrantyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitWarranty
	for rows.Next() {
		var r TransitWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.TransitRef, &r.TaxAmount, &r.Quantity, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

