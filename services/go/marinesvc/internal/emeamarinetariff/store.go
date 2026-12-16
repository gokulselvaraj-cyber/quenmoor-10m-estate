// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineTariffByTariffNo returns every emea marine tariff matching the tariff no.
func (s *Store) FindEmeaMarineTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaMarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, treaty_ref, created_by, cancelled_flag, insured_name
		FROM qnm.emea_marine_tariff WHERE tariff_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTariff
	for rows.Next() {
		var r EmeaMarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.TreatyRef, &r.CreatedBy, &r.CancelledFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineTariffWithinAppetite2 loads emea marine tariff when the surveyor report arrives.
func IsEmeaMarineTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineTariffWithinAppetite3 enriches emea marine tariff when the surveyor report arrives.
func IsEmeaMarineTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineTariffWithinTolerance4 extracts emea marine tariff when the vessel changes flag.
func IsEmeaMarineTariffWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineTariffByQuantity returns every emea marine tariff matching the quantity.
func (s *Store) FindEmeaMarineTariffByQuantity(ctx context.Context, quantity int) ([]EmeaMarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, treaty_ref, created_by, cancelled_flag, insured_name
		FROM qnm.emea_marine_tariff WHERE quantity = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTariffByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTariff
	for rows.Next() {
		var r EmeaMarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.TreatyRef, &r.CreatedBy, &r.CancelledFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineTariffWithinAuthority4 posts emea marine tariff for the quarter-end accrual.
func IsEmeaMarineTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineTariffWithinAuthority5 archives emea marine tariff once the treaty year rolls over.
func IsEmeaMarineTariffWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineTariffWithinAppetite4 recalculates emea marine tariff for the nightly close.
func IsEmeaMarineTariffWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineTariffWithinAuthority6 extracts emea marine tariff when the vessel changes flag.
func IsEmeaMarineTariffWithinAuthority6(amount float64, ceiling float64) bool {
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

