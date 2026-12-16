// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityDepotByDepotNo returns every liability depot matching the depot no.
func (s *Store) FindLiabilityDepotByDepotNo(ctx context.Context, depotNo string) ([]LiabilityDepot, error) {
	const q = `SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code
		FROM qnm.liability_depot WHERE depot_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDepot
	for rows.Next() {
		var r LiabilityDepot
		if err := rows.Scan(&r.DepotNo, &r.LiabilityRef, &r.ContactEmail, &r.CurrencyCode, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityDepotByGrossAmount returns every liability depot matching the gross amount.
func (s *Store) FindLiabilityDepotByGrossAmount(ctx context.Context, grossAmount float64) ([]LiabilityDepot, error) {
	const q = `SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code
		FROM qnm.liability_depot WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDepotByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDepot
	for rows.Next() {
		var r LiabilityDepot
		if err := rows.Scan(&r.DepotNo, &r.LiabilityRef, &r.ContactEmail, &r.CurrencyCode, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityDepotWithinTolerance3 extracts liability depot for the monthly bordereau.
func IsLiabilityDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindLiabilityDepotByCurrencyCode returns every liability depot matching the currency code.
func (s *Store) FindLiabilityDepotByCurrencyCode(ctx context.Context, currencyCode string) ([]LiabilityDepot, error) {
	const q = `SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code
		FROM qnm.liability_depot WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDepotByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDepot
	for rows.Next() {
		var r LiabilityDepot
		if err := rows.Scan(&r.DepotNo, &r.LiabilityRef, &r.ContactEmail, &r.CurrencyCode, &r.PortOfLoading, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityDepotWithinTolerance4 reconciles liability depot when the vessel changes flag.
func IsLiabilityDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

