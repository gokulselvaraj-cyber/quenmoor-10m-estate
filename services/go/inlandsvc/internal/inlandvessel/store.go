// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandVesselByVesselNo returns every inland vessel matching the vessel no.
func (s *Store) FindInlandVesselByVesselNo(ctx context.Context, vesselNo string) ([]InlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge
		FROM qnm.inland_vessel WHERE vessel_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []InlandVessel
	for rows.Next() {
		var r InlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.ReserveAmount, &r.PortOfLoading, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandVesselByTaxAmount returns every inland vessel matching the tax amount.
func (s *Store) FindInlandVesselByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge
		FROM qnm.inland_vessel WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandVesselByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandVessel
	for rows.Next() {
		var r InlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.ReserveAmount, &r.PortOfLoading, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandVesselBySumInsured returns every inland vessel matching the sum insured.
func (s *Store) FindInlandVesselBySumInsured(ctx context.Context, sumInsured float64) ([]InlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge
		FROM qnm.inland_vessel WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindInlandVesselBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []InlandVessel
	for rows.Next() {
		var r InlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.ReserveAmount, &r.PortOfLoading, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandVesselWithinAppetite3 validates inland vessel for the claims handler queue.
func IsInlandVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

