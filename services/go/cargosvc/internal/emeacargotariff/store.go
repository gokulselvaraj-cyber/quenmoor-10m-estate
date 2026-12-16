// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargotariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoTariffByTariffNo returns every emea cargo tariff matching the tariff no.
func (s *Store) FindEmeaCargoTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaCargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, cargo_class, country_code, status_code, lien_flag
		FROM qnm.emea_cargo_tariff WHERE tariff_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTariff
	for rows.Next() {
		var r EmeaCargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.CargoClass, &r.CountryCode, &r.StatusCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoTariffWithinTolerance3 flags emea cargo tariff for the quarter-end accrual.
func IsEmeaCargoTariffWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoTariffByLienFlag returns every emea cargo tariff matching the lien flag.
func (s *Store) FindEmeaCargoTariffByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaCargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, cargo_class, country_code, status_code, lien_flag
		FROM qnm.emea_cargo_tariff WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTariffByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTariff
	for rows.Next() {
		var r EmeaCargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.CargoClass, &r.CountryCode, &r.StatusCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoTariffWithinAuthority3 reverses emea cargo tariff for the nightly close.
func IsEmeaCargoTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

