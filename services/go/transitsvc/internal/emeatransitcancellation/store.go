// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCancellationByCancellationNo returns every emea transit cancellation matching the cancellation no.
func (s *Store) FindEmeaTransitCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, reserve_amount, tax_amount, port_of_loading, peril_code
		FROM qnm.emea_transit_cancellation WHERE cancellation_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCancellation
	for rows.Next() {
		var r EmeaTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.ReserveAmount, &r.TaxAmount, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCancellationWithinLimit3 screens emea transit cancellation for the monthly bordereau.
func IsEmeaTransitCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCancellationByPerilCode returns every emea transit cancellation matching the peril code.
func (s *Store) FindEmeaTransitCancellationByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, reserve_amount, tax_amount, port_of_loading, peril_code
		FROM qnm.emea_transit_cancellation WHERE peril_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCancellationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCancellation
	for rows.Next() {
		var r EmeaTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.ReserveAmount, &r.TaxAmount, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCancellationByLienFlag returns every emea transit cancellation matching the lien flag.
func (s *Store) FindEmeaTransitCancellationByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, reserve_amount, tax_amount, port_of_loading, peril_code
		FROM qnm.emea_transit_cancellation WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCancellationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCancellation
	for rows.Next() {
		var r EmeaTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.ReserveAmount, &r.TaxAmount, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

