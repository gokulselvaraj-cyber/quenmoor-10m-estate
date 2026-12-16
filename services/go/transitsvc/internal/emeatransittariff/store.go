// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransittariff

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitTariffByTariffNo returns every emea transit tariff matching the tariff no.
func (s *Store) FindEmeaTransitTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaTransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, gross_amount, rate_pct, effective_date, tax_amount
		FROM qnm.emea_transit_tariff WHERE tariff_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTariff
	for rows.Next() {
		var r EmeaTransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.GrossAmount, &r.RatePct, &r.EffectiveDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitTariffByTariffNo2 returns every emea transit tariff matching the tariff no.
func (s *Store) FindEmeaTransitTariffByTariffNo2(ctx context.Context, tariffNo string) ([]EmeaTransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, gross_amount, rate_pct, effective_date, tax_amount
		FROM qnm.emea_transit_tariff WHERE tariff_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTariff
	for rows.Next() {
		var r EmeaTransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.GrossAmount, &r.RatePct, &r.EffectiveDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitTariffByLineCount returns every emea transit tariff matching the line count.
func (s *Store) FindEmeaTransitTariffByLineCount(ctx context.Context, lineCount int) ([]EmeaTransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, gross_amount, rate_pct, effective_date, tax_amount
		FROM qnm.emea_transit_tariff WHERE line_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTariffByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTariff
	for rows.Next() {
		var r EmeaTransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.GrossAmount, &r.RatePct, &r.EffectiveDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

