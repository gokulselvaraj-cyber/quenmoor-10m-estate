// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleettariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetTariffByTariffNo returns every emea fleet tariff matching the tariff no.
func (s *Store) FindEmeaFleetTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaFleetTariff, error) {
	const q = `SELECT tariff_no, fleet_ref, net_amount, reserve_amount, status_code, expiry_date
		FROM qnm.emea_fleet_tariff WHERE tariff_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetTariff
	for rows.Next() {
		var r EmeaFleetTariff
		if err := rows.Scan(&r.TariffNo, &r.FleetRef, &r.NetAmount, &r.ReserveAmount, &r.StatusCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetTariffWithinAppetite4 archives emea fleet tariff once the treaty year rolls over.
func IsEmeaFleetTariffWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTariffWithinAppetite5 enriches emea fleet tariff ahead of the audit cut-off.
func IsEmeaFleetTariffWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetTariffWithinTolerance2 archives emea fleet tariff ahead of the audit cut-off.
func IsEmeaFleetTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

