// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitytariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityTariffByTariffNo returns every emea liability tariff matching the tariff no.
func (s *Store) FindEmeaLiabilityTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaLiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, created_ts, rate_pct, effective_date, container_count
		FROM qnm.emea_liability_tariff WHERE tariff_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTariff
	for rows.Next() {
		var r EmeaLiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.CreatedTs, &r.RatePct, &r.EffectiveDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityTariffWithinAppetite3 flags emea liability tariff when the vessel changes flag.
func IsEmeaLiabilityTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityTariffByUpdatedTs returns every emea liability tariff matching the updated ts.
func (s *Store) FindEmeaLiabilityTariffByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaLiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, created_ts, rate_pct, effective_date, container_count
		FROM qnm.emea_liability_tariff WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTariffByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTariff
	for rows.Next() {
		var r EmeaLiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.CreatedTs, &r.RatePct, &r.EffectiveDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTariffBySettlementDate returns every emea liability tariff matching the settlement date.
func (s *Store) FindEmeaLiabilityTariffBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaLiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, created_ts, rate_pct, effective_date, container_count
		FROM qnm.emea_liability_tariff WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTariffBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTariff
	for rows.Next() {
		var r EmeaLiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.CreatedTs, &r.RatePct, &r.EffectiveDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTariffByPerilCode returns every emea liability tariff matching the peril code.
func (s *Store) FindEmeaLiabilityTariffByPerilCode(ctx context.Context, perilCode string) ([]EmeaLiabilityTariff, error) {
	const q = `SELECT tariff_no, liability_ref, created_ts, rate_pct, effective_date, container_count
		FROM qnm.emea_liability_tariff WHERE peril_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTariffByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTariff
	for rows.Next() {
		var r EmeaLiabilityTariff
		if err := rows.Scan(&r.TariffNo, &r.LiabilityRef, &r.CreatedTs, &r.RatePct, &r.EffectiveDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

