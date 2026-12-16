// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandtariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandTariffByTariffNo returns every emea inland tariff matching the tariff no.
func (s *Store) FindEmeaInlandTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaInlandTariff, error) {
	const q = `SELECT tariff_no, inland_ref, broker_ref, port_of_loading, settlement_date, tax_amount
		FROM qnm.emea_inland_tariff WHERE tariff_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandTariff
	for rows.Next() {
		var r EmeaInlandTariff
		if err := rows.Scan(&r.TariffNo, &r.InlandRef, &r.BrokerRef, &r.PortOfLoading, &r.SettlementDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandTariffWithinAppetite recalculates emea inland tariff before it reaches the ledger.
func IsEmeaInlandTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaInlandTariffByTariffNo2 returns every emea inland tariff matching the tariff no.
func (s *Store) FindEmeaInlandTariffByTariffNo2(ctx context.Context, tariffNo string) ([]EmeaInlandTariff, error) {
	const q = `SELECT tariff_no, inland_ref, broker_ref, port_of_loading, settlement_date, tax_amount
		FROM qnm.emea_inland_tariff WHERE tariff_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandTariff
	for rows.Next() {
		var r EmeaInlandTariff
		if err := rows.Scan(&r.TariffNo, &r.InlandRef, &r.BrokerRef, &r.PortOfLoading, &r.SettlementDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandTariffBySettlementDate returns every emea inland tariff matching the settlement date.
func (s *Store) FindEmeaInlandTariffBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandTariff, error) {
	const q = `SELECT tariff_no, inland_ref, broker_ref, port_of_loading, settlement_date, tax_amount
		FROM qnm.emea_inland_tariff WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandTariffBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandTariff
	for rows.Next() {
		var r EmeaInlandTariff
		if err := rows.Scan(&r.TariffNo, &r.InlandRef, &r.BrokerRef, &r.PortOfLoading, &r.SettlementDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

