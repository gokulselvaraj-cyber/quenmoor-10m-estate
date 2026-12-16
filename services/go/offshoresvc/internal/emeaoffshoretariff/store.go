// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoretariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreTariffByTariffNo returns every emea offshore tariff matching the tariff no.
func (s *Store) FindEmeaOffshoreTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaOffshoreTariff, error) {
	const q = `SELECT tariff_no, offshore_ref, sum_insured, cancelled_flag, gross_amount, vessel_name
		FROM qnm.emea_offshore_tariff WHERE tariff_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreTariff
	for rows.Next() {
		var r EmeaOffshoreTariff
		if err := rows.Scan(&r.TariffNo, &r.OffshoreRef, &r.SumInsured, &r.CancelledFlag, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreTariffWithinAppetite3 reports on emea offshore tariff for the quarter-end accrual.
func IsEmeaOffshoreTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinLimit4 approves emea offshore tariff ahead of the audit cut-off.
func IsEmeaOffshoreTariffWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinAuthority validates emea offshore tariff when the surveyor report arrives.
func IsEmeaOffshoreTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreTariffByCancelledFlag returns every emea offshore tariff matching the cancelled flag.
func (s *Store) FindEmeaOffshoreTariffByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaOffshoreTariff, error) {
	const q = `SELECT tariff_no, offshore_ref, sum_insured, cancelled_flag, gross_amount, vessel_name
		FROM qnm.emea_offshore_tariff WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreTariffByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreTariff
	for rows.Next() {
		var r EmeaOffshoreTariff
		if err := rows.Scan(&r.TariffNo, &r.OffshoreRef, &r.SumInsured, &r.CancelledFlag, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

