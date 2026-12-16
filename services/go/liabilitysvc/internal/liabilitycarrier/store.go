// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCarrierByCarrierNo returns every liability carrier matching the carrier no.
func (s *Store) FindLiabilityCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]LiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code
		FROM qnm.liability_carrier WHERE carrier_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCarrier
	for rows.Next() {
		var r LiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.RatePct, &r.EffectiveDate, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCarrierWithinAuthority re-rates liability carrier for sanction screening.
func IsLiabilityCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityCarrierWithinTolerance2 reports on liability carrier for the nightly close.
func IsLiabilityCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

